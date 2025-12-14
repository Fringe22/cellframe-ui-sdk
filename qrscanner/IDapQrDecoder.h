/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 * 
 * Interface for QR code decoding from images
 */

#ifndef IDAP_QR_DECODER_H
#define IDAP_QR_DECODER_H

#include <QString>
#include <QImage>

/**
 * @brief Interface for QR code decoding
 * 
 * Abstract interface for decoding QR codes from:
 * - Image files
 * - QImage objects
 * 
 * Implementations may use different QR decoding libraries.
 */
class IDapQrDecoder {
public:
    virtual ~IDapQrDecoder() = default;
    
    /**
     * @brief Decode QR code from image file
     * @param imagePath Path to image file
     * @return Decoded string or empty string if decoding failed
     */
    virtual QString decodeFromFile(const QString& imagePath) = 0;
    
    /**
     * @brief Decode QR code from QImage
     * @param image Image to decode
     * @return Decoded string or empty string if decoding failed
     */
    virtual QString decodeFromImage(const QImage& image) = 0;
    
    /**
     * @brief Check if decoder is available/initialized
     * @return true if decoder is ready to use
     */
    virtual bool isAvailable() const = 0;
    
    /**
     * @brief Get last error message
     * @return Error message from last decode attempt
     */
    virtual QString lastError() const = 0;
};

#endif // IDAP_QR_DECODER_H

