#include "HttpRequestParser.h"

namespace {
bool tokenChar(uchar c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
        QByteArrayLiteral("!#$%&'*+-.^_`|~").contains(char(c));
}
bool fieldValueChar(uchar c) { return c == '\t' || (c >= 0x20 && c != 0x7f); }
QByteArray trimOws(QByteArray value) {
    while (!value.isEmpty() && (value.front() == ' ' || value.front() == '\t')) value.remove(0, 1);
    while (!value.isEmpty() && (value.back() == ' ' || value.back() == '\t')) value.chop(1);
    return value;
}
HttpRequestParse failure(HttpRequestParse::State state, const char *reason) {
    HttpRequestParse result; result.state = state; result.error = reason; return result;
}
} // namespace

HttpRequestParse parseHttpRequest(const QByteArray &buffer) {
    if (buffer.size() > 4096) return failure(HttpRequestParse::TooLarge, "Request too large");
    // A bare LF or CR followed by anything but LF is never valid HTTP/1.1 framing.
    for (int i = 0; i < buffer.size(); ++i) {
        if (buffer.at(i) == '\n' && (i == 0 || buffer.at(i - 1) != '\r'))
            return failure(HttpRequestParse::BadRequest, "Invalid line ending");
        if (buffer.at(i) == '\r' && i + 1 < buffer.size() && buffer.at(i + 1) != '\n')
            return failure(HttpRequestParse::BadRequest, "Invalid line ending");
    }
    const int boundary = buffer.indexOf("\r\n\r\n");
    if (boundary < 0) return buffer.size() > 2048 ? failure(HttpRequestParse::TooLarge, "Headers too large") : HttpRequestParse{};
    if (boundary + 4 > 2048) return failure(HttpRequestParse::TooLarge, "Headers too large");

    HttpRequestParse result;
    const QByteArray block = buffer.left(boundary);
    QList<QByteArray> lines;
    int start = 0;
    while (start <= block.size()) {
        const int end = block.indexOf("\r\n", start);
        if (end < 0) { lines.append(block.mid(start)); break; }
        lines.append(block.mid(start, end - start)); start = end + 2;
    }
    if (lines.isEmpty()) return failure(HttpRequestParse::BadRequest, "Missing request line");
    const QList<QByteArray> request = lines.first().split(' ');
    if (request.size() != 3 || request.at(0).isEmpty() || request.at(1).isEmpty() ||
        (request.at(0) != "GET" && request.at(0) != "POST") || request.at(2) != "HTTP/1.1" ||
        !request.at(1).startsWith('/') || request.at(1).contains('#'))
        return failure(HttpRequestParse::BadRequest, "Invalid request line");
    result.method = request.at(0); result.target = request.at(1);
    for (int i = 1; i < lines.size(); ++i) {
        const QByteArray &line = lines.at(i);
        const int colon = line.indexOf(':');
        if (colon <= 0) return failure(HttpRequestParse::BadRequest, "Invalid header");
        const QByteArray name = line.left(colon);
        for (char c : name) if (!tokenChar(uchar(c))) return failure(HttpRequestParse::BadRequest, "Invalid header name");
        QByteArray value = line.mid(colon + 1);
        for (char c : value) if (!fieldValueChar(uchar(c))) return failure(HttpRequestParse::BadRequest, "Invalid header value");
        const QByteArray key = name.toLower();
        if (result.headers.contains(key)) {
            // Unknown/list-valued browser fields are unused here. Reject ambiguity only
            // for fields that affect routing, framing, authentication or connection state.
            if (key == "host" || key == "content-length" || key == "transfer-encoding" ||
                key == "origin" || key == "authorization" || key == "content-type" ||
                key == "connection" || key == "upgrade")
                return failure(HttpRequestParse::BadRequest, "Duplicate control header");
            continue;
        }
        result.headers.insert(key, trimOws(value));
    }
    if (result.headers.contains("transfer-encoding")) return failure(HttpRequestParse::BadRequest, "Transfer-Encoding unsupported");
    if (result.headers.value("host").isEmpty()) return failure(HttpRequestParse::BadRequest, "Host required");
    const int bodyStart = boundary + 4;
    if (result.method == "GET") {
        if (result.headers.contains("content-length") || buffer.size() != bodyStart)
            return failure(HttpRequestParse::BadRequest, "GET body rejected");
    } else {
        const QByteArray lengthText = result.headers.value("content-length");
        if (lengthText.isEmpty()) return failure(HttpRequestParse::BadRequest, "Content-Length required");
        for (char c : lengthText) if (c < '0' || c > '9') return failure(HttpRequestParse::BadRequest, "Invalid Content-Length");
        bool ok = false;
        const uint length = lengthText.toUInt(&ok);
        if (!ok || length > 2048) return failure(HttpRequestParse::TooLarge, "Body too large");
        if (buffer.size() < bodyStart + int(length)) return HttpRequestParse{};
        if (buffer.size() != bodyStart + int(length)) return failure(HttpRequestParse::BadRequest, "Extra request data");
        result.body = buffer.mid(bodyStart, int(length));
    }
    result.state = HttpRequestParse::Complete;
    return result;
}
