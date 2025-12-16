/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 *
 * Native QR Scanner wrapper for Android ML Kit and iOS Vision Framework
 */

#ifndef DAP_NATIVE_QR_SCANNER_H
#define DAP_NATIVE_QR_SCANNER_H

#include <QObject>
#include <QImage>
#include <QString>
#include <QMutex>

/**
 * @brief Native QR Scanner using platform-specific APIs
 * 
 * Uses Google ML Kit on Android and Apple Vision Framework on iOS
 * for high-performance QR code detection (10-50ms per frame).
 * 
 * This class is a singleton and should be used via instance().
 */
class DapNativeQrScanner : public QObject {
    Q_OBJECT
    
public:
    /**
     * @brief Get singleton instance
     */
    static DapNativeQrScanner& instance();
    
    /**
     * @brief Check if native scanner is available on this platform
     */
    bool isAvailable() const;
    
    /**
     * @brief Start native QR scanning
     */
    void startScanning();
    
    /**
     * @brief Stop native QR scanning
     */
    void stopScanning();
    
    /**
     * @brief Check if currently scanning
     */
    bool isScanning() const;
    
    /**
     * @brief Process a QImage for QR detection
     * 
     * This is used for processing frames from Qt camera preview.
     * The method is optimized for real-time processing.
     * 
     * @param image QImage to process (will be converted to grayscale internally)
     */
    void processFrame(const QImage& image);
    
    /**
     * @brief Process raw image data for QR detection
     * 
     * @param data Raw image bytes
     * @param width Image width
     * @param height Image height
     * @param bytesPerRow Bytes per row (stride)
     * @param isGrayscale true if grayscale, false if RGBA
     */
    void processRawFrame(const uchar* data, int width, int height, 
                         int bytesPerRow, bool isGrayscale);
    
    /**
     * @brief Decode QR from image file (for gallery selection)
     * @param imagePath Path to image file
     * @return Decoded QR content or empty string
     */
    QString decodeFromFile(const QString& imagePath);
    
    /**
     * @brief Get last error message
     */
    QString lastError() const;
    
signals:
    /**
     * @brief Emitted when QR code is detected
     * @param result Decoded QR content
     */
    void qrCodeDetected(const QString& result);
    
    /**
     * @brief Emitted when error occurs
     * @param error Error message
     */
    void errorOccurred(const QString& error);
    
    /**
     * @brief Emitted when scanning state changes
     */
    void scanningChanged();
    
private:
    DapNativeQrScanner();
    ~DapNativeQrScanner();
    
    // Prevent copying
    DapNativeQrScanner(const DapNativeQrScanner&) = delete;
    DapNativeQrScanner& operator=(const DapNativeQrScanner&) = delete;
    
    // Platform-specific initialization
    void initPlatformScanner();
    void releasePlatformScanner();
    
    // State
    bool m_scanning = false;
    bool m_initialized = false;
    QString m_lastError;
    mutable QMutex m_mutex;
    
#ifdef Q_OS_ANDROID
    // Android JNI helpers
    void initAndroidScanner();
    void releaseAndroidScanner();
#endif
    
#ifdef Q_OS_IOS
    // iOS helpers
    void initIOSScanner();
    void releaseIOSScanner();
#endif
    
    // Friend functions for native callbacks
    friend void nativeQrDetectedCallback(const char* result, void* userData);
    friend void nativeQrErrorCallback(const char* error, void* userData);
};

#endif // DAP_NATIVE_QR_SCANNER_H

