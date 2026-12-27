#include "PairingQr.h"
#include <array>
#include <algorithm>

namespace {
constexpr int size = 33;
using Grid = std::array<std::array<bool, size>, size>;
int multiply(int a, int b) {
    int result = 0;
    for (int i = 7; i >= 0; --i) {
        result = (result << 1) ^ ((result >> 7) * 0x11D);
        result ^= ((b >> i) & 1) * a;
    }
    return result;
}
void mark(Grid &modules, Grid &function, int x, int y, bool dark) {
    if (x < 0 || y < 0 || x >= size || y >= size) return;
    modules[y][x] = dark; function[y][x] = true;
}
void finder(Grid &modules, Grid &function, int x, int y) {
    for (int dy = -4; dy <= 4; ++dy) for (int dx = -4; dx <= 4; ++dx) {
        const int d = std::max(std::abs(dx), std::abs(dy));
        mark(modules, function, x + dx, y + dy, d != 2 && d != 4);
    }
}
void format(Grid &modules, Grid &function) {
    const int data = 1 << 3; // Error correction L, mask 0.
    int remainder = data;
    for (int i = 0; i < 10; ++i) remainder = (remainder << 1) ^ ((remainder >> 9) * 0x537);
    const int bits = ((data << 10) | remainder) ^ 0x5412;
    const auto bit = [bits](int i) { return ((bits >> i) & 1) != 0; };
    for (int i = 0; i <= 5; ++i) mark(modules, function, 8, i, bit(i));
    mark(modules, function, 8, 7, bit(6));
    mark(modules, function, 8, 8, bit(7));
    mark(modules, function, 7, 8, bit(8));
    for (int i = 9; i < 15; ++i) mark(modules, function, 14 - i, 8, bit(i));
    for (int i = 0; i < 8; ++i) mark(modules, function, size - 1 - i, 8, bit(i));
    for (int i = 8; i < 15; ++i) mark(modules, function, 8, size - 15 + i, bit(i));
    mark(modules, function, 8, size - 8, true);
}
} // namespace

QImage pairingQr(const QByteArray &text) {
    if (text.isEmpty() || text.size() > 78) return {};
    QByteArray data(80, char(0));
    int bits = 0;
    const auto append = [&data, &bits](int value, int count) {
        for (int i = count - 1; i >= 0; --i) {
            if ((value >> i) & 1) data[bits / 8] = char(uchar(data.at(bits / 8)) | (1 << (7 - bits % 8)));
            ++bits;
        }
    };
    append(4, 4); append(text.size(), 8);
    for (char c : text) append(uchar(c), 8);
    append(0, std::min(4, 640 - bits));
    while (bits % 8) append(0, 1);
    for (int i = bits / 8; i < 80; ++i) data[i] = char(i % 2 == (bits / 8) % 2 ? 0xEC : 0x11);
    std::array<int, 21> generator{}; generator[0] = 1;
    int root = 1;
    for (int degree = 0; degree < 20; ++degree) {
        std::array<int, 21> next{};
        for (int i = 0; i <= degree; ++i) { next[i] ^= generator[i]; next[i + 1] ^= multiply(generator[i], root); }
        generator = next; root = multiply(root, 2);
    }
    QByteArray codewords = data + QByteArray(20, char(0));
    for (int i = 0; i < 80; ++i) {
        const int factor = uchar(codewords.at(i));
        for (int j = 0; j <= 20; ++j)
            codewords[i + j] = char(uchar(codewords.at(i + j)) ^ multiply(factor, generator[j]));
    }
    codewords.replace(0, 80, data);
    Grid modules{}, function{};
    finder(modules, function, 3, 3); finder(modules, function, size - 4, 3); finder(modules, function, 3, size - 4);
    for (int i = 8; i < size - 8; ++i) {
        mark(modules, function, 6, i, i % 2 == 0); mark(modules, function, i, 6, i % 2 == 0);
    }
    for (int dy = -2; dy <= 2; ++dy) for (int dx = -2; dx <= 2; ++dx)
        mark(modules, function, 26 + dx, 26 + dy, std::max(std::abs(dx), std::abs(dy)) != 1);
    format(modules, function);
    int index = 0;
    for (int right = size - 1; right >= 1; right -= 2) {
        if (right == 6) right = 5;
        for (int vertical = 0; vertical < size; ++vertical) {
            const int y = ((right + 1) & 2) == 0 ? size - 1 - vertical : vertical;
            for (int dx = 0; dx < 2; ++dx) {
                const int x = right - dx;
                if (function[y][x]) continue;
                const bool value = index < codewords.size() * 8 && ((uchar(codewords.at(index / 8)) >> (7 - index % 8)) & 1);
                modules[y][x] = value ^ ((x + y) % 2 == 0); ++index;
            }
        }
    }
    QImage image((size + 8) * 6, (size + 8) * 6, QImage::Format_RGB32);
    image.fill(Qt::white);
    for (int y = 0; y < size; ++y) for (int x = 0; x < size; ++x) if (modules[y][x])
        for (int py = 0; py < 6; ++py) for (int px = 0; px < 6; ++px) image.setPixel(6 * (x + 4) + px, 6 * (y + 4) + py, qRgb(0, 0, 0));
    return image;
}
