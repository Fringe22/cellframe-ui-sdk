/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 *
 * DapBarcode - Result object for barcode/QR code detection
 */

#ifndef DAP_BARCODE_H
#define DAP_BARCODE_H

#include <QObject>
#include <QString>
#include <QByteArray>
#include <QPoint>
#include <QRect>
#include <ReadBarcode.h>

namespace DapQrScanner {

Q_NAMESPACE

/**
 * @brief Barcode format types
 */
enum class BarcodeFormat {
    None            = 0,
    Aztec           = (1 << 0),
    Codabar         = (1 << 1),
    Code39          = (1 << 2),
    Code93          = (1 << 3),
    Code128         = (1 << 4),
    DataBar         = (1 << 5),
    DataBarExpanded = (1 << 6),
    DataMatrix      = (1 << 7),
    EAN8            = (1 << 8),
    EAN13           = (1 << 9),
    ITF             = (1 << 10),
    MaxiCode        = (1 << 11),
    PDF417          = (1 << 12),
    QRCode          = (1 << 13),
    UPCA            = (1 << 14),
    UPCE            = (1 << 15),
    MicroQRCode     = (1 << 16),
    RMQRCode        = (1 << 17),
    DXFilmEdge      = (1 << 18),
    DataBarLimited  = (1 << 19),

    LinearCodes = Codabar | Code39 | Code93 | Code128 | EAN8 | EAN13 | ITF | 
                  DataBar | DataBarExpanded | DataBarLimited | DXFilmEdge | UPCA | UPCE,
    MatrixCodes = Aztec | DataMatrix | MaxiCode | PDF417 | QRCode | MicroQRCode | RMQRCode,
};
Q_ENUM_NS(BarcodeFormat)

/**
 * @brief Content type of the barcode
 */
enum class ContentType { 
    Text, 
    Binary, 
    Mixed, 
    GS1, 
    ISO15434, 
    UnknownECI 
};
Q_ENUM_NS(ContentType)

/**
 * @brief Position of barcode corners in the image
 */
class Position {
    Q_GADGET
    Q_PROPERTY(QPoint topLeft READ topLeft CONSTANT)
    Q_PROPERTY(QPoint topRight READ topRight CONSTANT)
    Q_PROPERTY(QPoint bottomRight READ bottomRight CONSTANT)
    Q_PROPERTY(QPoint bottomLeft READ bottomLeft CONSTANT)

public:
    Position() = default;
    Position(QPoint tl, QPoint tr, QPoint br, QPoint bl)
        : m_topLeft(tl), m_topRight(tr), m_bottomRight(br), m_bottomLeft(bl) {}

    QPoint topLeft() const { return m_topLeft; }
    QPoint topRight() const { return m_topRight; }
    QPoint bottomRight() const { return m_bottomRight; }
    QPoint bottomLeft() const { return m_bottomLeft; }

private:
    QPoint m_topLeft;
    QPoint m_topRight;
    QPoint m_bottomRight;
    QPoint m_bottomLeft;
};

/**
 * @brief Barcode detection result
 * 
 * Contains all information about a detected barcode including:
 * - Decoded text content
 * - Raw bytes
 * - Format type
 * - Position in image
 */
class Barcode {
    Q_GADGET
    Q_PROPERTY(bool isValid READ isValid CONSTANT)
    Q_PROPERTY(QString text READ text CONSTANT)
    Q_PROPERTY(QByteArray bytes READ bytes CONSTANT)
    Q_PROPERTY(DapQrScanner::BarcodeFormat format READ format CONSTANT)
    Q_PROPERTY(QString formatName READ formatName CONSTANT)
    Q_PROPERTY(DapQrScanner::ContentType contentType READ contentType CONSTANT)
    Q_PROPERTY(QString contentTypeName READ contentTypeName CONSTANT)
    Q_PROPERTY(DapQrScanner::Position position READ position CONSTANT)

public:
    Barcode() = default;

    /**
     * @brief Construct from ZXing result
     */
    explicit Barcode(ZXing::Barcode&& zxBarcode) : m_valid(zxBarcode.isValid()) {
        if (m_valid) {
            m_text = QString::fromStdString(zxBarcode.text());
            auto& rawBytes = zxBarcode.bytes();
            m_bytes = QByteArray(reinterpret_cast<const char*>(rawBytes.data()), 
                                 static_cast<int>(rawBytes.size()));
            m_format = static_cast<BarcodeFormat>(zxBarcode.format());
            m_contentType = static_cast<ContentType>(zxBarcode.contentType());
            m_formatName = QString::fromStdString(ZXing::ToString(zxBarcode.format()));
            m_contentTypeName = QString::fromStdString(ZXing::ToString(zxBarcode.contentType()));
            
            auto& pos = zxBarcode.position();
            m_position = Position(
                QPoint(pos[0].x, pos[0].y),
                QPoint(pos[1].x, pos[1].y),
                QPoint(pos[2].x, pos[2].y),
                QPoint(pos[3].x, pos[3].y)
            );
        }
    }

    bool isValid() const { return m_valid; }
    QString text() const { return m_text; }
    QByteArray bytes() const { return m_bytes; }
    BarcodeFormat format() const { return m_format; }
    QString formatName() const { return m_formatName; }
    ContentType contentType() const { return m_contentType; }
    QString contentTypeName() const { return m_contentTypeName; }
    Position position() const { return m_position; }

private:
    bool m_valid = false;
    QString m_text;
    QByteArray m_bytes;
    BarcodeFormat m_format = BarcodeFormat::None;
    QString m_formatName;
    ContentType m_contentType = ContentType::Text;
    QString m_contentTypeName;
    Position m_position;
};

} // namespace DapQrScanner

Q_DECLARE_METATYPE(DapQrScanner::Position)
Q_DECLARE_METATYPE(DapQrScanner::Barcode)

#endif // DAP_BARCODE_H

