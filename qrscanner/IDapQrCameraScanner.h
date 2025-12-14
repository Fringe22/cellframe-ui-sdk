/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 * 
 * Interface for QR code camera scanning
 */

#ifndef IDAP_QR_CAMERA_SCANNER_H
#define IDAP_QR_CAMERA_SCANNER_H

#include <QObject>
#include <QString>

/**
 * @brief Interface for QR code camera scanning
 * 
 * Abstract interface for real-time QR code scanning from camera.
 * Implementations handle platform-specific camera access and permissions.
 */
class IDapQrCameraScanner : public QObject {
    Q_OBJECT

public:
    explicit IDapQrCameraScanner(QObject* parent = nullptr) : QObject(parent) {}
    virtual ~IDapQrCameraScanner() = default;
    
    /**
     * @brief Check if scanner is currently active
     */
    virtual bool isScanning() const = 0;
    
    /**
     * @brief Check if camera permission is granted
     */
    virtual bool hasPermission() const = 0;
    
    /**
     * @brief Check if camera functionality is available on this platform
     */
    virtual bool isCameraEnabled() const = 0;
    
    /**
     * @brief Get the last detected QR code result
     */
    virtual QString lastResult() const = 0;

public slots:
    /**
     * @brief Request camera permission (runtime)
     */
    virtual void requestPermission() = 0;
    
    /**
     * @brief Start scanning for QR codes
     */
    virtual void startScanning() = 0;
    
    /**
     * @brief Stop scanning
     */
    virtual void stopScanning() = 0;
    
    /**
     * @brief Decode QR code from image file (gallery)
     * @param imagePath Path to image file (file:// URL or local path)
     * @return Decoded QR content or empty string on failure
     */
    virtual QString decodeFromImage(const QString& imagePath) = 0;
    
    /**
     * @brief Open native image picker for gallery selection
     */
    virtual void openImagePicker() = 0;

signals:
    /**
     * @brief Emitted when scanning state changes
     */
    void scanningChanged();
    
    /**
     * @brief Emitted when permission state changes
     */
    void permissionChanged();
    
    /**
     * @brief Emitted when a QR code is detected
     * @param result The decoded QR code content
     */
    void qrCodeDetected(const QString& result);
    
    /**
     * @brief Emitted when an error occurs
     * @param error Error message
     */
    void errorOccurred(const QString& error);
    
    /**
     * @brief Emitted when image is selected from gallery
     * @param imagePath Path to the selected image
     */
    void imageSelected(const QString& imagePath);
    
    /**
     * @brief Emitted when permission request completes
     * @param granted Whether permission was granted
     */
    void permissionRequestCompleted(bool granted);
};

#endif // IDAP_QR_CAMERA_SCANNER_H

