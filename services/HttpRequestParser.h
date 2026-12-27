#pragma once
#include <QByteArray>
#include <QHash>

// One bounded HTTP/1.1 request per connection; no chunked bodies or pipelining.
struct HttpRequestParse {
    enum State { Incomplete, Complete, BadRequest, TooLarge } state = Incomplete;
    QByteArray method, target, body;
    QHash<QByteArray, QByteArray> headers;
    QByteArray error;
};

HttpRequestParse parseHttpRequest(const QByteArray &buffer);
