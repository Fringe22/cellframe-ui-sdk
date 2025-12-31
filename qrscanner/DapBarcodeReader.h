/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 *
 * DapBarcodeReader - QML component for real-time barcode/QR code detection
 * 
 * Cross-platform implementation using Qt Multimedia and ZXing-cpp.
 * No native code required - works on Android and iOS with pure C++/Qt.
 */

#ifndef DAP_BARCODE_READER_H
#define DAP_BARCODE_READER_H

#include <QObject>
#include <QVideoSink>
#include <QVideoFrame>
#include <QThreadPool>
#include <QElapsedTimer>
#include <QTimer>
#include <QMutex>
#include <QImage>
#include <QVariant>
#include <QtQml/qqmlregistration.h>

#include "DapBarcode.h"
#include "DapFrameConverter.h"

namespace DapQrScanner {

/**
 * @brief QML component for real-time barcode detection from camera
 * 
 * Usage in QML:
 * @code
 * import DapQrScanner 1.0
 * 
 * Camera { id: camera }
 * CaptureSession { camera: camera; videoOutput: videoOutput }
 * VideoOutput { id: videoOutput }
 * 
 * DapBarcodeReader {
 *     videoSink: videoOutput.videoSink
 *     formats: DapQrScanner.QRCode
 *     onBarcodeFound: (barcode) => console.log(barcode.text)
 * }
 * @endcode
 */
class DapBarcodeReader : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_NAMED_ELEMENT(DapBarcodeReader)

    // Video sink to receive frames from
    Q_PROPERTY(QVideoSink* videoSink READ videoSink WRITE setVideoSink NOTIFY videoSinkChanged)
    
    // Barcode formats to detect (bitfield of BarcodeFormat)
    Q_PROPERTY(int formats READ formats WRITE setFormats NOTIFY formatsChanged)
    
    // Detection options
    Q_PROPERTY(bool tryHarder READ tryHarder WRITE setTryHarder NOTIFY tryHarderChanged)
    Q_PROPERTY(bool tryRotate READ tryRotate WRITE setTryRotate NOTIFY tryRotateChanged)
    Q_PROPERTY(bool tryInvert READ tryInvert WRITE setTryInvert NOTIFY tryInvertChanged)
    Q_PROPERTY(bool tryDownscale READ tryDownscale WRITE setTryDownscale NOTIFY tryDownscaleChanged)
    
    // Active state
    Q_PROPERTY(bool active READ isActive WRITE setActive NOTIFY activeChanged)
    
    // Last detection time in milliseconds (for debugging/profiling)
    Q_PROPERTY(int lastDetectionTime READ lastDetectionTime NOTIFY lastDetectionTimeChanged)
    
    // Cooldown after successful detection (milliseconds)
    Q_PROPERTY(int cooldownMs READ cooldownMs WRITE setCooldownMs NOTIFY cooldownMsChanged)

public:
    explicit DapBarcodeReader(QObject* parent = nullptr);
    ~DapBarcodeReader() override;

    // Properties
    QVideoSink* videoSink() const { return m_videoSink; }
    void setVideoSink(QVideoSink* sink);

    int formats() const;
    void setFormats(int formats);

    bool tryHarder() const { return m_options.tryHarder(); }
    void setTryHarder(bool value);

    bool tryRotate() const { return m_options.tryRotate(); }
    void setTryRotate(bool value);

    bool tryInvert() const { return m_options.tryInvert(); }
    void setTryInvert(bool value);

    bool tryDownscale() const { return m_options.tryDownscale(); }
    void setTryDownscale(bool value);

    bool isActive() const { return m_active; }
    void setActive(bool active);

    int lastDetectionTime() const { return m_lastDetectionTime; }

    int cooldownMs() const { return m_cooldownMs; }
    void setCooldownMs(int ms);

public slots:
    /**
     * @brief Decode barcode from image file
     * @param imagePath Path to image (file:// URL or local path)
     * @return Decoded barcode or invalid barcode if not found
     */
    DapQrScanner::Barcode decodeFromFile(const QString& imagePath);

    /**
     * @brief Decode barcode from QImage
     * @param image Image to decode
     * @return Decoded barcode or invalid barcode if not found
     */
    DapQrScanner::Barcode decodeFromImage(const QImage& image);

    /**
     * @brief Decode barcode from QVariant (for QML grabToImage result)
     * @param imageVariant QVariant containing QImage from grabToImage result.image
     * @return Decoded barcode or invalid barcode if not found
     */
    Q_INVOKABLE DapQrScanner::Barcode decodeFromVariant(const QVariant& imageVariant);

    /**
     * @brief Process a single video frame
     * @param frame Video frame to process
     * @return Decoded barcode or invalid barcode if not found
     * 
     * This is called automatically when videoSink receives frames.
     * Can also be called manually for custom processing.
     */
    DapQrScanner::Barcode processFrame(const QVideoFrame& frame);

signals:
    // Property change signals
    void videoSinkChanged();
    void formatsChanged();
    void tryHarderChanged();
    void tryRotateChanged();
    void tryInvertChanged();
    void tryDownscaleChanged();
    void activeChanged();
    void lastDetectionTimeChanged();
    void cooldownMsChanged();

    /**
     * @brief Emitted when a barcode is successfully detected
     * @param barcode The detected barcode with all information
     */
    void barcodeFound(const DapQrScanner::Barcode& barcode);

    /**
     * @brief Emitted when frame processing fails to find any barcode
     * 
     * Useful for UI feedback during scanning.
     */
    void scanFailed();

    /**
     * @brief Emitted when an error occurs
     * @param error Error description
     */
    void errorOccurred(const QString& error);

private slots:
    void onVideoFrameChanged(const QVideoFrame& frame);
    void onCooldownFinished();

private:
    void processFrameAsync(const QVideoFrame& frame);

    QVideoSink* m_videoSink = nullptr;
    ZXing::ReaderOptions m_options;
    QThreadPool m_threadPool;
    QTimer m_cooldownTimer;
    QMutex m_mutex;
    
    bool m_active = true;
    bool m_inCooldown = false;
    int m_lastDetectionTime = 0;
    int m_cooldownMs = 1500;  // 1.5 second cooldown after detection
    int m_formats = 0;        // Cached format value for QML
};

/**
 * @brief Register QML types for the DapQrScanner module
 * 
 * Call this in main() before creating QQmlEngine:
 * @code
 * DapQrScanner::registerQmlTypes();
 * @endcode
 */
void registerQmlTypes();

} // namespace DapQrScanner

#endif // DAP_BARCODE_READER_H

