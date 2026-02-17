/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 *
 * DapBarcodeReader implementation
 */

#include "DapBarcodeReader.h"

#include <QFile>
#include <QUrl>
#include <QDebug>
#include <QQmlEngine>
#include <QVariant>
#include <QTransform>

#define LOG_TAG "[DapBarcodeReader]"

namespace DapQrScanner {

DapBarcodeReader::DapBarcodeReader(QObject* parent)
    : QObject(parent)
{
    // Configure thread pool - single thread to avoid frame race conditions
    m_threadPool.setMaxThreadCount(1);
    
    // Default options for real-time scanning
    m_formats = static_cast<int>(ZXing::BarcodeFormat::QRCode);
    m_options.setFormats(ZXing::BarcodeFormat::QRCode);
    m_options.setTryHarder(false);      // Faster for real-time
    m_options.setTryRotate(false);      // Faster for real-time
    m_options.setTryInvert(true);       // Support inverted QR codes
    m_options.setTryDownscale(true);    // Better for high-res cameras
    m_options.setMaxNumberOfSymbols(1); // Stop after first detection
    
    // Setup cooldown timer
    m_cooldownTimer.setSingleShot(true);
    connect(&m_cooldownTimer, &QTimer::timeout, 
            this, &DapBarcodeReader::onCooldownFinished);
    
    qInfo() << LOG_TAG << "Created";
}

DapBarcodeReader::~DapBarcodeReader()
{
    // Wait for any pending processing
    m_threadPool.clear();
    m_threadPool.waitForDone(1000);
    
    qInfo() << LOG_TAG << "Destroyed";
}

void DapBarcodeReader::setVideoSink(QVideoSink* sink)
{
    if (m_videoSink == sink) {
        return;
    }

    // Disconnect from old sink
    if (m_videoSink) {
        disconnect(m_videoSink, &QVideoSink::videoFrameChanged,
                   this, &DapBarcodeReader::onVideoFrameChanged);
    }

    m_videoSink = sink;

    // Connect to new sink
    if (m_videoSink && m_active) {
        connect(m_videoSink, &QVideoSink::videoFrameChanged,
                this, &DapBarcodeReader::onVideoFrameChanged,
                Qt::DirectConnection);
    }

    emit videoSinkChanged();
    qInfo() << LOG_TAG << "Video sink changed:" << (sink ? "set" : "null");
}

int DapBarcodeReader::formats() const
{
    return m_formats;
}

void DapBarcodeReader::setFormats(int formats)
{
    if (m_formats != formats) {
        m_formats = formats;
        m_options.setFormats(static_cast<ZXing::BarcodeFormat>(formats));
        emit formatsChanged();
    }
}

void DapBarcodeReader::setTryHarder(bool value)
{
    if (m_options.tryHarder() != value) {
        m_options.setTryHarder(value);
        emit tryHarderChanged();
    }
}

void DapBarcodeReader::setTryRotate(bool value)
{
    if (m_options.tryRotate() != value) {
        m_options.setTryRotate(value);
        emit tryRotateChanged();
    }
}

void DapBarcodeReader::setTryInvert(bool value)
{
    if (m_options.tryInvert() != value) {
        m_options.setTryInvert(value);
        emit tryInvertChanged();
    }
}

void DapBarcodeReader::setTryDownscale(bool value)
{
    if (m_options.tryDownscale() != value) {
        m_options.setTryDownscale(value);
        emit tryDownscaleChanged();
    }
}

void DapBarcodeReader::setActive(bool active)
{
    if (m_active == active) {
        return;
    }

    m_active = active;

    if (m_videoSink) {
        if (active) {
            connect(m_videoSink, &QVideoSink::videoFrameChanged,
                    this, &DapBarcodeReader::onVideoFrameChanged,
                    Qt::DirectConnection);
        } else {
            disconnect(m_videoSink, &QVideoSink::videoFrameChanged,
                       this, &DapBarcodeReader::onVideoFrameChanged);
        }
    }

    if (!active) {
        m_cooldownTimer.stop();
        m_inCooldown = false;
    }

    emit activeChanged();
    qInfo() << LOG_TAG << "Active:" << active;
}

void DapBarcodeReader::setCooldownMs(int ms)
{
    if (m_cooldownMs != ms) {
        m_cooldownMs = ms;
        emit cooldownMsChanged();
    }
}

void DapBarcodeReader::onVideoFrameChanged(const QVideoFrame& frame)
{
    // Skip if not active or in cooldown
    if (!m_active || m_inCooldown) {
        return;
    }

    // Skip if thread pool is busy (previous frame still processing)
    if (m_threadPool.activeThreadCount() >= m_threadPool.maxThreadCount()) {
        return;
    }

    processFrameAsync(frame);
}

void DapBarcodeReader::processFrameAsync(const QVideoFrame& frame)
{
    // Copy frame for thread-safe processing
    QVideoFrame frameCopy = frame;
    
    m_threadPool.start([this, frameCopy]() {
        QElapsedTimer timer;
        timer.start();

        auto barcodes = FrameConverter::readBarcodes(frameCopy, m_options);
        
        int elapsed = static_cast<int>(timer.elapsed());
        
        if (!barcodes.empty()) {
            Barcode result(std::move(barcodes[0]));
            
            // Thread-safe emission
            QMetaObject::invokeMethod(this, [this, result, elapsed]() {
                m_lastDetectionTime = elapsed;
                emit lastDetectionTimeChanged();
                
                // Start cooldown
                m_inCooldown = true;
                m_cooldownTimer.start(m_cooldownMs);
                
                qInfo() << LOG_TAG << "Barcode found:" << result.formatName()
                        << "text length:" << result.text().length()
                        << "time:" << elapsed << "ms";
                
                emit barcodeFound(result);
            }, Qt::QueuedConnection);
        } else {
            QMetaObject::invokeMethod(this, [this, elapsed]() {
                m_lastDetectionTime = elapsed;
                emit lastDetectionTimeChanged();
                emit scanFailed();
            }, Qt::QueuedConnection);
        }
    });
}

void DapBarcodeReader::onCooldownFinished()
{
    m_inCooldown = false;
    qInfo() << LOG_TAG << "Cooldown finished, scanning resumed";
}

Barcode DapBarcodeReader::processFrame(const QVideoFrame& frame)
{
    QElapsedTimer timer;
    timer.start();

    auto barcodes = FrameConverter::readBarcodes(frame, m_options);
    
    m_lastDetectionTime = static_cast<int>(timer.elapsed());
    emit lastDetectionTimeChanged();

    if (!barcodes.empty()) {
        Barcode result(std::move(barcodes[0]));
        emit barcodeFound(result);
        return result;
    }

    emit scanFailed();
    return Barcode();
}

Barcode DapBarcodeReader::decodeFromFile(const QString& imagePath)
{
    qInfo() << LOG_TAG << "Decoding from file:" << imagePath;
    
    QString localPath = imagePath;
    if (imagePath.startsWith("file://")) {
        QUrl url(imagePath);
        localPath = url.toLocalFile();
    }

    if (!QFile::exists(localPath)) {
        emit errorOccurred(tr("File not found: %1").arg(localPath));
        return Barcode();
    }

    QImage image(localPath);
    if (image.isNull()) {
        emit errorOccurred(tr("Failed to load image: %1").arg(localPath));
        return Barcode();
    }

    return decodeFromImage(image);
}

Barcode DapBarcodeReader::decodeFromImage(const QImage& image)
{
    if (image.isNull()) {
        qWarning() << LOG_TAG << "decodeFromImage: image is null!";
        emit errorOccurred(tr("Invalid image"));
        return Barcode();
    }

    QElapsedTimer timer;
    timer.start();


    // Use thorough options - ZXing handles rotations internally with setTryRotate
    ZXing::ReaderOptions options = m_options;
    options.setTryHarder(true);
    options.setTryRotate(true);
    options.setTryInvert(true);
    options.setTryDownscale(true);

    auto barcodes = FrameConverter::readBarcodes(image, options);
    
    m_lastDetectionTime = static_cast<int>(timer.elapsed());
    emit lastDetectionTimeChanged();

    if (!barcodes.empty()) {
        Barcode result(std::move(barcodes[0]));
        qInfo() << LOG_TAG << "Decoded from image:" << result.formatName()
                << "time:" << m_lastDetectionTime << "ms";
        emit barcodeFound(result);
        return result;
    }

    return Barcode();
}

Barcode DapBarcodeReader::decodeFromVariant(const QVariant& imageVariant)
{
    
    // Convert QVariant to QImage (from QML grabToImage result.image)
    QImage image = imageVariant.value<QImage>();
    
    if (image.isNull()) {
        // Try alternative conversion
        if (imageVariant.canConvert<QImage>()) {
            image = imageVariant.value<QImage>();
        }
    }
    
    if (image.isNull()) {
        return Barcode();
    }
    
    return decodeFromImage(image);
}

void registerQmlTypes()
{
    qRegisterMetaType<DapQrScanner::BarcodeFormat>("DapQrScanner::BarcodeFormat");
    qRegisterMetaType<DapQrScanner::ContentType>("DapQrScanner::ContentType");
    qRegisterMetaType<DapQrScanner::Position>("DapQrScanner::Position");
    qRegisterMetaType<DapQrScanner::Barcode>("DapQrScanner::Barcode");
    
    qmlRegisterUncreatableMetaObject(
        DapQrScanner::staticMetaObject,
        "DapQrScanner", 1, 0,
        "DapQrScanner",
        QStringLiteral("Access to enums only")
    );
    
    qmlRegisterType<DapBarcodeReader>("DapQrScanner", 1, 0, "DapBarcodeReader");
    
    qInfo() << LOG_TAG << "QML types registered";
}

} // namespace DapQrScanner

