#pragma once
#include <QByteArray>
#include <QImage>

// Fixed QR version 4-L, byte mode, up to 78 ASCII bytes. Generated only on pairing.
QImage pairingQr(const QByteArray &text);
