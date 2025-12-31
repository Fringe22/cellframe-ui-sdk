/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 *
 * DapFrameConverter - Converts QVideoFrame to ZXing ImageView
 * 
 * Handles all common video frame formats from Android and iOS cameras:
 * - YUV formats (NV12, NV21, YUV420P) - extracts Y plane for grayscale
 * - RGB formats (ARGB, RGBA, BGRA) - direct conversion
 * - Packed YUV (YUYV, UYVY) - extracts luminance with stride
 */

#ifndef DAP_FRAME_CONVERTER_H
#define DAP_FRAME_CONVERTER_H

#include <QVideoFrame>
#include <QImage>
#include <ReadBarcode.h>

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QVideoFrameFormat>
#endif

namespace DapQrScanner {

/**
 * @brief Converts QVideoFrame to format suitable for ZXing barcode detection
 * 
 * This class handles the complexity of different video frame formats
 * across Android and iOS platforms. It extracts pixel data in a format
 * that ZXing can process efficiently.
 */
class FrameConverter {
public:
    /**
     * @brief Frame data ready for ZXing processing
     */
    struct FrameData {
        const uint8_t* data = nullptr;
        int width = 0;
        int height = 0;
        int bytesPerLine = 0;
        ZXing::ImageFormat format = ZXing::ImageFormat::None;
        int pixelStride = 0;    // For packed formats like YUYV
        int pixelOffset = 0;    // Offset to luminance in packed formats
        bool valid = false;
    };

    /**
     * @brief Convert QVideoFrame to FrameData for ZXing
     * @param frame Video frame to convert
     * @return FrameData structure with pixel access info
     * 
     * The frame must be mapped before calling this function.
     * Returns invalid FrameData if format is not supported.
     */
    static FrameData convert(const QVideoFrame& frame);

    /**
     * @brief Create ZXing ImageView from FrameData
     * @param data FrameData from convert()
     * @return ZXing ImageView ready for barcode detection
     */
    static ZXing::ImageView toImageView(const FrameData& data);

    /**
     * @brief Read barcodes directly from QVideoFrame
     * @param frame Video frame (will be mapped internally)
     * @param options ZXing reader options
     * @return List of detected barcodes
     * 
     * Convenience method that handles frame mapping, conversion,
     * and barcode detection in one call.
     */
    static ZXing::Barcodes readBarcodes(const QVideoFrame& frame, 
                                        const ZXing::ReaderOptions& options = {});

    /**
     * @brief Read barcodes from QImage
     * @param image Image to scan
     * @param options ZXing reader options
     * @return List of detected barcodes
     */
    static ZXing::Barcodes readBarcodes(const QImage& image,
                                        const ZXing::ReaderOptions& options = {});

private:
    /**
     * @brief Get ZXing ImageFormat from QImage format
     */
    static ZXing::ImageFormat imageFormatFromQImage(const QImage& img);
};

} // namespace DapQrScanner

#endif // DAP_FRAME_CONVERTER_H

