/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 * 
 * QR code camera scanner for mobile platforms
 */

#ifndef DAP_QR_CAMERA_SCANNER_H
#define DAP_QR_CAMERA_SCANNER_H

#include "IDapQrCameraScanner.h"

#include <QQmlEngine>
#include <QImage>
#include <QTimer>
#include <QMutex>

#ifdef CAMERA_SCANNER_ENABLED
#include <QVideoSink>
#include <QVideoFrame>
#endif

#ifdef Q_OS_ANDROID
#include <QJniObject>
#endif

/**
 * @brief QR Code Camera Scanner for mobile platforms
 * 
 * Provides real-time QR code scanning from camera feed.
 * Uses ZXing-cpp for QR code detection.
 * On desktop platforms, camera functionality is disabled.
 */
class DapQrCameraScanner : public IDapQrCameraScanner {
    Q_OBJECT
    QML_ELEMENT
    QML_NAMED_ELEMENT(QrCameraScanner)
    
    Q_PROPERTY(bool scanning READ isScanning NOTIFY scanningChanged)
    Q_PROPERTY(bool hasPermission READ hasPermission NOTIFY permissionChanged)
    Q_PROPERTY(QString lastResult READ lastResult NOTIFY qrCodeDetected)
    Q_PROPERTY(bool cameraEnabled READ isCameraEnabled CONSTANT)
#ifdef CAMERA_SCANNER_ENABLED
    Q_PROPERTY(QVideoSink* videoSink READ videoSink WRITE setVideoSink NOTIFY videoSinkChanged)
    Q_PROPERTY(bool torchEnabled READ isTorchEnabled WRITE setTorchEnabled NOTIFY torchEnabledChanged)
#endif

public:
    explicit DapQrCameraScanner(QObject* parent = nullptr);
    ~DapQrCameraScanner() override;
    
    bool isScanning() const override { return m_scanning; }
    bool hasPermission() const override { return m_hasPermission; }
    QString lastResult() const override { return m_lastResult; }
    
#ifdef CAMERA_SCANNER_ENABLED
    bool isCameraEnabled() const override { return true; }
    QVideoSink* videoSink() const { return m_videoSink; }
    void setVideoSink(QVideoSink* sink);
    bool isTorchEnabled() const { return m_torchEnabled; }
    void setTorchEnabled(bool enabled);
    
signals:
    void videoSinkChanged();
    void torchEnabledChanged();
#else
    bool isCameraEnabled() const override { return false; }
#endif

public slots:
    Q_INVOKABLE void requestPermission() override;
    Q_INVOKABLE void startScanning() override;
    Q_INVOKABLE void stopScanning() override;
    Q_INVOKABLE QString decodeFromImage(const QString& imagePath) override;
    Q_INVOKABLE void openImagePicker() override;

private slots:
#ifdef CAMERA_SCANNER_ENABLED
    void processVideoFrame(const QVideoFrame& frame);
#endif
    void onPermissionResult(bool granted);

private:
#ifdef CAMERA_SCANNER_ENABLED
    QImage videoFrameToImage(const QVideoFrame& frame);
    QString detectQrCode(const QImage& image);
#endif
    
    void checkPermission();
    
#ifdef Q_OS_ANDROID
    void requestAndroidPermission();
    void openAndroidImagePicker();
#endif

#ifdef Q_OS_IOS
    void requestIOSPermission();
    void openIOSImagePicker();
#endif
    
#ifdef CAMERA_SCANNER_ENABLED
    QVideoSink* m_videoSink = nullptr;
    bool m_torchEnabled = false;
    QTimer* m_processTimer = nullptr;
    bool m_processingFrame = false;
    QMutex m_processMutex;
    bool m_detectionCooldown = false;
    QTimer* m_cooldownTimer = nullptr;
    
    static constexpr int PROCESS_INTERVAL_MS = 100;
    static constexpr int COOLDOWN_MS = 2000;
#endif
    
    bool m_scanning = false;
    bool m_hasPermission = false;
    QString m_lastResult;
};

#endif // DAP_QR_CAMERA_SCANNER_H

