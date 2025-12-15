/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

// This file uses ZXing - isolated to avoid conflicts with other headers

#include "DapQrDecoder.h"
#include <QFile>
#include <QUrl>
#include <QDebug>

// ZXing headers
#include <ReadBarcode.h>

#define LOG_TAG "[DapQrDecoder]"

DapQrDecoder::DapQrDecoder() {
    // No initialization needed - ZXing is statically linked
}

DapQrDecoder& DapQrDecoder::instance() {
    static DapQrDecoder s_instance;
    return s_instance;
}

bool DapQrDecoder::isAvailable() const {
    return true;  // ZXing is always available (statically linked)
}

QString DapQrDecoder::lastError() const {
    return m_lastError;
}

QString DapQrDecoder::decodeFromFile(const QString& imagePath) {
    m_lastError.clear();
    
    qInfo() << LOG_TAG << "Decoding QR from file:" << imagePath;
    
    // Convert file:// URL to local path
    QString localPath = imagePath;
    if (imagePath.startsWith("file://")) {
        QUrl url(imagePath);
        localPath = url.toLocalFile();
    }
    
    // Check file exists
    if (!QFile::exists(localPath)) {
        m_lastError = "Image file not found: " + localPath;
        qWarning() << LOG_TAG << m_lastError;
        return QString();
    }
    
    // Load image
    QImage image(localPath);
    if (image.isNull()) {
        m_lastError = "Failed to load image: " + localPath;
        qWarning() << LOG_TAG << m_lastError;
        return QString();
    }
    
    qInfo() << LOG_TAG << "Image loaded:" << image.width() << "x" << image.height();
    
    return decodeFromImage(image);
}

QString DapQrDecoder::decodeFromImage(const QImage& image) {
    return decodeFromImageInternal(image, true);  // Full mode with tryHarder
}

QString DapQrDecoder::decodeFromImageFast(const QImage& image) {
    return decodeFromImageInternal(image, false);  // Fast mode for real-time
}

QString DapQrDecoder::decodeFromImageInternal(const QImage& image, bool thorough) {
    m_lastError.clear();
    
    if (image.isNull()) {
        m_lastError = "Invalid image (null)";
        return QString();
    }
    
    // Convert to grayscale (fastest for ZXing)
    QImage convertedImage = image.convertToFormat(QImage::Format_Grayscale8);
    if (convertedImage.isNull()) {
        convertedImage = image.convertToFormat(QImage::Format_RGBA8888);
    }
    
    if (convertedImage.isNull()) {
        m_lastError = "Failed to convert image format";
        return QString();
    }
    
    try {
        ZXing::ImageView imageView(
            convertedImage.bits(),
            convertedImage.width(),
            convertedImage.height(),
            convertedImage.format() == QImage::Format_Grayscale8 
                ? ZXing::ImageFormat::Lum 
                : ZXing::ImageFormat::RGBA
        );
        
        ZXing::ReaderOptions options;
        options.setFormats(ZXing::BarcodeFormat::QRCode);
        
        if (thorough) {
            // Full mode for gallery images - try all rotations and harder detection
            options.setTryHarder(true);
            options.setTryRotate(true);
        } else {
            // Fast mode for real-time - no tryHarder but allow rotation
            options.setTryHarder(false);
            options.setTryRotate(true);  // QR on screens may be rotated
        }
        
        auto barcodes = ZXing::ReadBarcodes(imageView, options);
        
        if (!barcodes.empty()) {
            return QString::fromStdString(barcodes[0].text());
        } else {
            m_lastError = "No QR code found";
            return QString();
        }
    } catch (const std::exception& e) {
        m_lastError = QString("ZXing error: %1").arg(e.what());
        return QString();
    }
}

