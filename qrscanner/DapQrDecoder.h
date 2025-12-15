/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 * 
 * QR code decoder using ZXing library
 */

#ifndef DAP_QR_DECODER_H
#define DAP_QR_DECODER_H

#include "IDapQrDecoder.h"

/**
 * @brief QR code decoder implementation using ZXing library
 * 
 * Provides QR code decoding from images using the ZXing-cpp library.
 * Supports various image formats through QImage.
 */
class DapQrDecoder : public IDapQrDecoder {
public:
    DapQrDecoder();
    ~DapQrDecoder() override = default;
    
    /**
     * @brief Decode QR code from image file
     * @param imagePath Path to image file (supports file:// URLs)
     * @return Decoded string or empty string if decoding failed
     */
    QString decodeFromFile(const QString& imagePath) override;
    
    /**
     * @brief Decode QR code from QImage
     * @param image Image to decode
     * @return Decoded string or empty string if decoding failed
     */
    QString decodeFromImage(const QImage& image) override;
    
    /**
     * @brief Fast decode for real-time scanning (no rotation, no tryHarder)
     * @param image Image to decode
     * @return Decoded string or empty string if decoding failed
     */
    QString decodeFromImageFast(const QImage& image);
    
    /**
     * @brief Check if ZXing decoder is available
     * @return Always true (ZXing is statically linked)
     */
    bool isAvailable() const override;
    
    /**
     * @brief Get last error message
     * @return Error message from last decode attempt
     */
    QString lastError() const override;
    
    /**
     * @brief Get singleton instance
     * @return Shared decoder instance
     */
    static DapQrDecoder& instance();

private:
    QString decodeFromImageInternal(const QImage& image, bool thorough);
    QString m_lastError;
};

#endif // DAP_QR_DECODER_H

