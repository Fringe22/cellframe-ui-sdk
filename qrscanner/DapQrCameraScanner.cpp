/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapQrCameraScanner.h"
#include "DapQrDecoder.h"

#include <QDebug>
#include <QUrl>
#include <QFile>
#include <QGuiApplication>
#include <cstring>

#ifdef CAMERA_SCANNER_ENABLED
#include <QPermissions>
#include <QVideoFrameFormat>
#include <ReadBarcode.h>
#endif

#ifdef Q_OS_ANDROID
#include <QCoreApplication>
#include <QJniObject>
#include <QJniEnvironment>
#endif

#define LOG_TAG "[DapQrCameraScanner]"

DapQrCameraScanner::DapQrCameraScanner(QObject* parent)
    : IDapQrCameraScanner(parent)
{
    qInfo() << LOG_TAG << "Created";
    
#ifdef CAMERA_SCANNER_ENABLED
    m_processTimer = new QTimer(this);
    m_processTimer->setInterval(PROCESS_INTERVAL_MS);
    m_processTimer->setSingleShot(true);
    
    m_cooldownTimer = new QTimer(this);
    m_cooldownTimer->setInterval(COOLDOWN_MS);
    m_cooldownTimer->setSingleShot(true);
    connect(m_cooldownTimer, &QTimer::timeout, this, [this]() {
        m_detectionCooldown = false;
        qInfo() << LOG_TAG << "Detection cooldown ended";
    });
#endif
    
    checkPermission();
}

DapQrCameraScanner::~DapQrCameraScanner()
{
    stopScanning();
    qInfo() << LOG_TAG << "Destroyed";
}

#ifdef CAMERA_SCANNER_ENABLED
void DapQrCameraScanner::setVideoSink(QVideoSink* sink)
{
    if (m_videoSink == sink)
        return;
    
    if (m_videoSink) {
        disconnect(m_videoSink, &QVideoSink::videoFrameChanged, 
                   this, &DapQrCameraScanner::processVideoFrame);
    }
    
    m_videoSink = sink;
    
    if (m_videoSink && m_scanning) {
        connect(m_videoSink, &QVideoSink::videoFrameChanged,
                this, &DapQrCameraScanner::processVideoFrame);
    }
    
    emit videoSinkChanged();
    qInfo() << LOG_TAG << "Video sink changed:" << (sink ? "set" : "null");
}

void DapQrCameraScanner::setTorchEnabled(bool enabled)
{
    if (m_torchEnabled == enabled)
        return;
    
    m_torchEnabled = enabled;
    emit torchEnabledChanged();
    qInfo() << LOG_TAG << "Torch enabled:" << enabled;
}
#endif

void DapQrCameraScanner::checkPermission()
{
#ifdef CAMERA_SCANNER_ENABLED
    QCameraPermission cameraPermission;
    Qt::PermissionStatus status = qApp->checkPermission(cameraPermission);
    m_hasPermission = (status == Qt::PermissionStatus::Granted);
    qInfo() << LOG_TAG << "Camera permission status:" << static_cast<int>(status);
#else
    m_hasPermission = false;
#endif
    
    emit permissionChanged();
}

void DapQrCameraScanner::requestPermission()
{
    qInfo() << LOG_TAG << "Requesting camera permission...";
    
#ifdef CAMERA_SCANNER_ENABLED
    QCameraPermission cameraPermission;
    qApp->requestPermission(cameraPermission, this, [this](const QPermission& permission) {
        bool granted = (permission.status() == Qt::PermissionStatus::Granted);
        onPermissionResult(granted);
    });
#else
    emit errorOccurred(tr("Camera scanning not supported on desktop"));
    onPermissionResult(false);
#endif
}

#ifdef Q_OS_ANDROID
void DapQrCameraScanner::requestAndroidPermission()
{
    requestPermission();
}

void DapQrCameraScanner::openAndroidImagePicker()
{
    qInfo() << LOG_TAG << "Opening Android image picker...";
    
    QJniObject intent("android/content/Intent", "()V");
    intent.callObjectMethod("setAction", "(Ljava/lang/String;)Landroid/content/Intent;",
                            QJniObject::fromString("android.intent.action.PICK").object<jstring>());
    intent.callObjectMethod("setType", "(Ljava/lang/String;)Landroid/content/Intent;",
                            QJniObject::fromString("image/*").object<jstring>());
    
    QJniObject activity = QNativeInterface::QAndroidApplication::context();
    if (activity.isValid()) {
        activity.callMethod<void>("startActivity", "(Landroid/content/Intent;)V", intent.object());
    } else {
        qWarning() << LOG_TAG << "Failed to get Android activity";
        emit errorOccurred(tr("Failed to open image picker"));
    }
}
#endif

#ifdef Q_OS_IOS
void DapQrCameraScanner::requestIOSPermission()
{
    requestPermission();
}

void DapQrCameraScanner::openIOSImagePicker()
{
    qInfo() << LOG_TAG << "Opening iOS image picker...";
    emit errorOccurred(tr("Use gallery button to select image"));
}
#endif

void DapQrCameraScanner::onPermissionResult(bool granted)
{
    qInfo() << LOG_TAG << "Permission result:" << granted;
    m_hasPermission = granted;
    emit permissionChanged();
    emit permissionRequestCompleted(granted);
    
    if (!granted) {
        emit errorOccurred(tr("Camera permission denied"));
    }
}

void DapQrCameraScanner::startScanning()
{
#ifdef CAMERA_SCANNER_ENABLED
    if (m_scanning)
        return;
    
    if (!m_hasPermission) {
        qWarning() << LOG_TAG << "Cannot start scanning - no permission";
        emit errorOccurred(tr("Camera permission required"));
        return;
    }
    
    qInfo() << LOG_TAG << "Starting QR scanning...";
    m_scanning = true;
    m_lastResult.clear();
    m_detectionCooldown = false;
    
    if (m_videoSink) {
        connect(m_videoSink, &QVideoSink::videoFrameChanged,
                this, &DapQrCameraScanner::processVideoFrame);
    }
    
    emit scanningChanged();
#else
    emit errorOccurred(tr("Camera scanning not supported on desktop"));
#endif
}

void DapQrCameraScanner::stopScanning()
{
#ifdef CAMERA_SCANNER_ENABLED
    if (!m_scanning)
        return;
    
    qInfo() << LOG_TAG << "Stopping QR scanning...";
    m_scanning = false;
    
    if (m_videoSink) {
        disconnect(m_videoSink, &QVideoSink::videoFrameChanged,
                   this, &DapQrCameraScanner::processVideoFrame);
    }
    
    m_processTimer->stop();
    m_cooldownTimer->stop();
    m_detectionCooldown = false;
    
    emit scanningChanged();
#endif
}

#ifdef CAMERA_SCANNER_ENABLED
void DapQrCameraScanner::processVideoFrame(const QVideoFrame& frame)
{
    // Early exit checks without locking
    if (!m_scanning || m_detectionCooldown)
        return;
    
    if (m_processingFrame || m_processTimer->isActive())
        return;
    
    // Validate frame before processing
    if (!frame.isValid()) {
        return;
    }
    
    QMutexLocker locker(&m_processMutex);
    m_processingFrame = true;
    
    try {
        QImage image = videoFrameToImage(frame);
        if (image.isNull()) {
            m_processingFrame = false;
            return;
        }
        
        QString result = detectQrCode(image);
        
        if (!result.isEmpty()) {
            qInfo() << LOG_TAG << "QR code detected, length:" << result.length();
            m_lastResult = result;
            m_detectionCooldown = true;
            m_cooldownTimer->start();
            
            emit qrCodeDetected(result);
        }
    } catch (const std::exception& e) {
        qWarning() << LOG_TAG << "Exception in processVideoFrame:" << e.what();
    } catch (...) {
        qWarning() << LOG_TAG << "Unknown exception in processVideoFrame";
    }
    
    m_processingFrame = false;
    m_processTimer->start();
}

QImage DapQrCameraScanner::videoFrameToImage(const QVideoFrame& frame)
{
    if (!frame.isValid()) {
        return QImage();
    }
    
    try {
        // Copy frame to avoid threading issues
        QVideoFrame mappedFrame = frame;
        
        // Check pixel format before mapping
        auto pixelFormat = mappedFrame.pixelFormat();
        if (pixelFormat == QVideoFrameFormat::Format_Invalid) {
            return QImage();
        }
        
        // Check for YUV formats BEFORE mapping - these are common on Android
        // and Qt's toImage() crashes on them
        bool isYuvFormat = (pixelFormat == QVideoFrameFormat::Format_YUV420P ||
                           pixelFormat == QVideoFrameFormat::Format_YUV422P ||
                           pixelFormat == QVideoFrameFormat::Format_NV12 ||
                           pixelFormat == QVideoFrameFormat::Format_NV21 ||
                           pixelFormat == QVideoFrameFormat::Format_IMC1 ||
                           pixelFormat == QVideoFrameFormat::Format_IMC2 ||
                           pixelFormat == QVideoFrameFormat::Format_IMC3 ||
                           pixelFormat == QVideoFrameFormat::Format_IMC4 ||
                           pixelFormat == QVideoFrameFormat::Format_P010 ||
                           pixelFormat == QVideoFrameFormat::Format_P016 ||
                           pixelFormat == QVideoFrameFormat::Format_Y8 ||
                           pixelFormat == QVideoFrameFormat::Format_Y16 ||
                           pixelFormat == QVideoFrameFormat::Format_SamplerExternalOES ||
                           pixelFormat == QVideoFrameFormat::Format_SamplerRect);
        
        if (!mappedFrame.map(QVideoFrame::ReadOnly)) {
            return QImage();
        }
        
        QImage image;
        
        if (isYuvFormat && mappedFrame.planeCount() > 0) {
            // Y plane is always grayscale luminance - perfect for QR detection
            // This avoids calling toImage() which crashes on Android for YUV formats
            const uchar* yPlane = mappedFrame.bits(0);
            int yStride = mappedFrame.bytesPerLine(0);
            int width = mappedFrame.width();
            int height = mappedFrame.height();
            
            if (yPlane && width > 0 && height > 0 && yStride >= width) {
                // Create grayscale image from Y plane
                image = QImage(width, height, QImage::Format_Grayscale8);
                if (!image.isNull()) {
                    for (int y = 0; y < height; ++y) {
                        memcpy(image.scanLine(y), yPlane + y * yStride, width);
                    }
                }
            }
        } else {
            // For RGB/RGBA formats, Qt's toImage() should work safely
            // Only call for formats known to be safe
            bool isSafeFormat = (pixelFormat == QVideoFrameFormat::Format_ARGB8888 ||
                                pixelFormat == QVideoFrameFormat::Format_ARGB8888_Premultiplied ||
                                pixelFormat == QVideoFrameFormat::Format_XRGB8888 ||
                                pixelFormat == QVideoFrameFormat::Format_BGRA8888 ||
                                pixelFormat == QVideoFrameFormat::Format_BGRA8888_Premultiplied ||
                                pixelFormat == QVideoFrameFormat::Format_XBGR8888 ||
                                pixelFormat == QVideoFrameFormat::Format_ABGR8888 ||
                                pixelFormat == QVideoFrameFormat::Format_RGBA8888 ||
                                pixelFormat == QVideoFrameFormat::Format_RGBX8888);
            
            if (isSafeFormat) {
                image = mappedFrame.toImage();
                if (!image.isNull()) {
                    image = image.convertToFormat(QImage::Format_Grayscale8);
                }
            }
        }
        
        mappedFrame.unmap();
        
        // Log unsupported formats occasionally for debugging
        if (image.isNull()) {
            static int nullCount = 0;
            if (++nullCount % 500 == 1) {
                qWarning() << LOG_TAG << "Unsupported pixel format:" << static_cast<int>(pixelFormat);
            }
        }
        
        return image;
        
    } catch (const std::exception& e) {
        qWarning() << LOG_TAG << "Exception in videoFrameToImage:" << e.what();
        return QImage();
    } catch (...) {
        qWarning() << LOG_TAG << "Unknown exception in videoFrameToImage";
        return QImage();
    }
}

QString DapQrCameraScanner::detectQrCode(const QImage& image)
{
    if (image.isNull())
        return QString();
    
    try {
        ZXing::ImageView imageView(
            image.bits(),
            image.width(),
            image.height(),
            ZXing::ImageFormat::Lum
        );
        
        ZXing::ReaderOptions options;
        options.setFormats(ZXing::BarcodeFormat::QRCode);
        options.setTryHarder(false);
        options.setTryRotate(false);
        
        auto barcodes = ZXing::ReadBarcodes(imageView, options);
        
        if (!barcodes.empty()) {
            return QString::fromStdString(barcodes[0].text());
        }
    } catch (const std::exception& e) {
        qWarning() << LOG_TAG << "ZXing error:" << e.what();
    }
    
    return QString();
}
#endif

QString DapQrCameraScanner::decodeFromImage(const QString& imagePath)
{
    qInfo() << LOG_TAG << "Decoding QR from image:" << imagePath;
    
    QString result = DapQrDecoder::instance().decodeFromFile(imagePath);
    
    if (!result.isEmpty()) {
        m_lastResult = result;
        emit qrCodeDetected(result);
    }
    
    return result;
}

void DapQrCameraScanner::openImagePicker()
{
    qInfo() << LOG_TAG << "Opening image picker...";
    
#ifdef Q_OS_ANDROID
    openAndroidImagePicker();
#elif defined(Q_OS_IOS)
    openIOSImagePicker();
#else
    emit errorOccurred(tr("Use file dialog to select image"));
#endif
}

