/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 *
 * Native QR Scanner implementation using platform-specific APIs
 */

#include "DapNativeQrScanner.h"
#include <QDebug>
#include <QFile>
#include <QUrl>
#include <QMetaObject>

#ifdef Q_OS_ANDROID
#include <QJniObject>
#include <QJniEnvironment>
#include <QCoreApplication>
#endif

#ifdef Q_OS_IOS
#include "IOSQrScanner.h"
#endif

#define LOG_TAG "[DapNativeQrScanner]"

// ==================== Native Callbacks ====================

/**
 * Callback from native code when QR is detected
 */
void nativeQrDetectedCallback(const char* result, void* userData) {
    auto* scanner = static_cast<DapNativeQrScanner*>(userData);
    if (scanner && result) {
        QString qrResult = QString::fromUtf8(result);
        // Use queued connection to ensure thread safety
        QMetaObject::invokeMethod(scanner, [scanner, qrResult]() {
            emit scanner->qrCodeDetected(qrResult);
        }, Qt::QueuedConnection);
    }
}

/**
 * Callback from native code when error occurs
 */
void nativeQrErrorCallback(const char* error, void* userData) {
    auto* scanner = static_cast<DapNativeQrScanner*>(userData);
    if (scanner && error) {
        QString errorMsg = QString::fromUtf8(error);
        QMetaObject::invokeMethod(scanner, [scanner, errorMsg]() {
            emit scanner->errorOccurred(errorMsg);
        }, Qt::QueuedConnection);
    }
}

// ==================== Android JNI ====================

#ifdef Q_OS_ANDROID

// JNI callback when QR is detected (called from Java)
extern "C" JNIEXPORT void JNICALL
Java_com_cellframe_wallet_MLKitQrScanner_nativeOnQrDetected(
    JNIEnv* env, jclass /*cls*/, jlong nativePtr, jstring result) {
    
    if (nativePtr == 0 || result == nullptr) {
        return;
    }
    
    const char* resultStr = env->GetStringUTFChars(result, nullptr);
    if (resultStr) {
        nativeQrDetectedCallback(resultStr, reinterpret_cast<void*>(nativePtr));
        env->ReleaseStringUTFChars(result, resultStr);
    }
}

// JNI callback when error occurs (called from Java)
extern "C" JNIEXPORT void JNICALL
Java_com_cellframe_wallet_MLKitQrScanner_nativeOnError(
    JNIEnv* env, jclass /*cls*/, jlong nativePtr, jstring error) {
    
    if (nativePtr == 0 || error == nullptr) {
        return;
    }
    
    const char* errorStr = env->GetStringUTFChars(error, nullptr);
    if (errorStr) {
        nativeQrErrorCallback(errorStr, reinterpret_cast<void*>(nativePtr));
        env->ReleaseStringUTFChars(error, errorStr);
    }
}

#endif // Q_OS_ANDROID

// ==================== DapNativeQrScanner Implementation ====================

DapNativeQrScanner::DapNativeQrScanner()
    : QObject(nullptr)
{
    qInfo() << LOG_TAG << "Creating native QR scanner";
    initPlatformScanner();
}

DapNativeQrScanner::~DapNativeQrScanner() {
    qInfo() << LOG_TAG << "Destroying native QR scanner";
    stopScanning();
    releasePlatformScanner();
}

DapNativeQrScanner& DapNativeQrScanner::instance() {
    static DapNativeQrScanner s_instance;
    return s_instance;
}

bool DapNativeQrScanner::isAvailable() const {
#if defined(Q_OS_ANDROID) || defined(Q_OS_IOS)
    return true;
#else
    return false;
#endif
}

void DapNativeQrScanner::startScanning() {
    QMutexLocker locker(&m_mutex);
    
    if (m_scanning) {
        qWarning() << LOG_TAG << "Already scanning";
        return;
    }
    
    qInfo() << LOG_TAG << "Starting native scanning";
    
#ifdef Q_OS_ANDROID
    // Call Java static method to start scanning
    QJniObject::callStaticMethod<void>(
        "com/cellframe/wallet/MLKitQrScanner",
        "startScanningStatic",
        "(J)V",
        reinterpret_cast<jlong>(this)
    );
#endif
    
#ifdef Q_OS_IOS
    startIOSQrScanning();
#endif
    
    m_scanning = true;
    emit scanningChanged();
}

void DapNativeQrScanner::stopScanning() {
    QMutexLocker locker(&m_mutex);
    
    if (!m_scanning) {
        return;
    }
    
    qInfo() << LOG_TAG << "Stopping native scanning";
    
#ifdef Q_OS_ANDROID
    QJniObject::callStaticMethod<void>(
        "com/cellframe/wallet/MLKitQrScanner",
        "stopScanningStatic"
    );
#endif
    
#ifdef Q_OS_IOS
    stopIOSQrScanning();
#endif
    
    m_scanning = false;
    emit scanningChanged();
}

bool DapNativeQrScanner::isScanning() const {
    QMutexLocker locker(&m_mutex);
    return m_scanning;
}

void DapNativeQrScanner::processFrame(const QImage& image) {
    if (!m_scanning || image.isNull()) {
        return;
    }
    
    // Convert to grayscale for better performance
    QImage grayscale = image;
    if (image.format() != QImage::Format_Grayscale8) {
        grayscale = image.convertToFormat(QImage::Format_Grayscale8);
    }
    
    if (grayscale.isNull()) {
        return;
    }
    
    processRawFrame(grayscale.constBits(), 
                    grayscale.width(), 
                    grayscale.height(),
                    grayscale.bytesPerLine(), 
                    true);
}

void DapNativeQrScanner::processRawFrame(const uchar* data, int width, int height, 
                                          int bytesPerRow, bool isGrayscale) {
    if (!m_scanning || !data || width <= 0 || height <= 0) {
        return;
    }
    
#ifdef Q_OS_ANDROID
    // Create byte array and pass to Java
    QJniEnvironment env;
    jsize size = bytesPerRow * height;
    jbyteArray jdata = env->NewByteArray(size);
    if (jdata) {
        env->SetByteArrayRegion(jdata, 0, size, reinterpret_cast<const jbyte*>(data));
        
        // NV21 format code is 17 in Android
        int format = isGrayscale ? 0 : 17;
        
        QJniObject::callStaticMethod<void>(
            "com/cellframe/wallet/MLKitQrScanner",
            "analyzeFrameStatic",
            "([BIII)V",
            jdata,
            width,
            height,
            format
        );
        
        env->DeleteLocalRef(jdata);
    }
#endif
    
#ifdef Q_OS_IOS
    processIOSQrFrame(data, width, height, bytesPerRow, isGrayscale);
#endif
}

QString DapNativeQrScanner::decodeFromFile(const QString& imagePath) {
    qInfo() << LOG_TAG << "Decoding from file:" << imagePath;
    
    QString localPath = imagePath;
    if (imagePath.startsWith("file://")) {
        QUrl url(imagePath);
        localPath = url.toLocalFile();
    }
    
#ifdef Q_OS_ANDROID
    // For Android, we can use ML Kit's image decoder
    // Load the image and process it
    QImage image(localPath);
    if (!image.isNull()) {
        QImage grayscale = image.convertToFormat(QImage::Format_Grayscale8);
        if (!grayscale.isNull()) {
            // For file decoding, we'll use a synchronous approach
            // Create byte array and call Java
            QJniEnvironment env;
            jsize size = grayscale.bytesPerLine() * grayscale.height();
            jbyteArray jdata = env->NewByteArray(size);
            if (jdata) {
                env->SetByteArrayRegion(jdata, 0, size, 
                    reinterpret_cast<const jbyte*>(grayscale.constBits()));
                
                QJniObject::callStaticMethod<void>(
                    "com/cellframe/wallet/MLKitQrScanner",
                    "analyzeFrameStatic",
                    "([BIII)V",
                    jdata,
                    grayscale.width(),
                    grayscale.height(),
                    0  // Grayscale format
                );
                
                env->DeleteLocalRef(jdata);
            }
        }
    }
    // Note: Result will come via callback asynchronously
    return QString();
#endif
    
#ifdef Q_OS_IOS
    QByteArray pathBytes = localPath.toUtf8();
    const char* result = decodeIOSQrFromImage(pathBytes.constData());
    if (result) {
        return QString::fromUtf8(result);
    }
    return QString();
#endif
    
    // Fallback: not available on desktop
    return QString();
}

QString DapNativeQrScanner::lastError() const {
    QMutexLocker locker(&m_mutex);
    return m_lastError;
}

void DapNativeQrScanner::initPlatformScanner() {
    qInfo() << LOG_TAG << "Initializing platform scanner";
    
#ifdef Q_OS_ANDROID
    initAndroidScanner();
#endif
    
#ifdef Q_OS_IOS
    initIOSScanner();
#endif
    
    m_initialized = true;
}

void DapNativeQrScanner::releasePlatformScanner() {
    if (!m_initialized) {
        return;
    }
    
    qInfo() << LOG_TAG << "Releasing platform scanner";
    
#ifdef Q_OS_ANDROID
    releaseAndroidScanner();
#endif
    
#ifdef Q_OS_IOS
    releaseIOSScanner();
#endif
    
    m_initialized = false;
}

#ifdef Q_OS_ANDROID
void DapNativeQrScanner::initAndroidScanner() {
    qInfo() << LOG_TAG << "Initializing Android ML Kit scanner";
    // ML Kit is initialized lazily in Java
}

void DapNativeQrScanner::releaseAndroidScanner() {
    qInfo() << LOG_TAG << "Releasing Android ML Kit scanner";
    QJniObject scanner = QJniObject::callStaticObjectMethod(
        "com/cellframe/wallet/MLKitQrScanner",
        "getInstance",
        "()Lcom/cellframe/wallet/MLKitQrScanner;"
    );
    if (scanner.isValid()) {
        scanner.callMethod<void>("release");
    }
}
#endif

#ifdef Q_OS_IOS
void DapNativeQrScanner::initIOSScanner() {
    qInfo() << LOG_TAG << "Initializing iOS Vision scanner";
    initIOSQrScanner(nativeQrDetectedCallback, nativeQrErrorCallback, this);
}

void DapNativeQrScanner::releaseIOSScanner() {
    qInfo() << LOG_TAG << "Releasing iOS Vision scanner";
    releaseIOSQrScanner();
}
#endif

