/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 *
 * DapFrameConverter implementation
 */

#include "DapFrameConverter.h"
#include <QDebug>
#include <QScopeGuard>

#define LOG_TAG "[DapFrameConverter]"

namespace DapQrScanner {

FrameConverter::FrameData FrameConverter::convert(const QVideoFrame& frame)
{
    FrameData result;
    
    if (!frame.isValid()) {
        return result;
    }

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    auto pixelFormat = frame.pixelFormat();
    
    // Determine format and extraction parameters
    switch (pixelFormat) {
    // ARGB formats
    case QVideoFrameFormat::Format_ARGB8888:
    case QVideoFrameFormat::Format_ARGB8888_Premultiplied:
    case QVideoFrameFormat::Format_RGBX8888:
#if Q_BYTE_ORDER == Q_LITTLE_ENDIAN
        result.format = ZXing::ImageFormat::BGRA;
#else
        result.format = ZXing::ImageFormat::ARGB;
#endif
        break;

    // BGRA formats
    case QVideoFrameFormat::Format_BGRA8888:
    case QVideoFrameFormat::Format_BGRA8888_Premultiplied:
    case QVideoFrameFormat::Format_BGRX8888:
#if Q_BYTE_ORDER == Q_LITTLE_ENDIAN
        result.format = ZXing::ImageFormat::RGBA;
#else
        result.format = ZXing::ImageFormat::ABGR;
#endif
        break;

    // RGBA/ABGR formats
    case QVideoFrameFormat::Format_RGBA8888:
        result.format = ZXing::ImageFormat::RGBA;
        break;
    case QVideoFrameFormat::Format_ABGR8888:
#if Q_BYTE_ORDER == Q_LITTLE_ENDIAN
        result.format = ZXing::ImageFormat::RGBA;
#else
        result.format = ZXing::ImageFormat::ABGR;
#endif
        break;

    // YUV planar formats - extract Y plane (luminance/grayscale)
    case QVideoFrameFormat::Format_YUV420P:
    case QVideoFrameFormat::Format_YUV422P:
    case QVideoFrameFormat::Format_NV12:
    case QVideoFrameFormat::Format_NV21:
    case QVideoFrameFormat::Format_IMC1:
    case QVideoFrameFormat::Format_IMC2:
    case QVideoFrameFormat::Format_IMC3:
    case QVideoFrameFormat::Format_IMC4:
    case QVideoFrameFormat::Format_YV12:
        result.format = ZXing::ImageFormat::Lum;
        break;

    // 10/16-bit YUV formats
    case QVideoFrameFormat::Format_P010:
    case QVideoFrameFormat::Format_P016:
        result.format = ZXing::ImageFormat::Lum;
        result.pixelStride = 1;  // Take every other byte (high byte of 16-bit)
        break;

    // Packed YUV formats
    case QVideoFrameFormat::Format_UYVY:
        result.format = ZXing::ImageFormat::Lum;
        result.pixelStride = 2;
        result.pixelOffset = 1;  // Y is second byte in UYVY
        break;
    case QVideoFrameFormat::Format_YUYV:
        result.format = ZXing::ImageFormat::Lum;
        result.pixelStride = 2;
        result.pixelOffset = 0;  // Y is first byte in YUYV
        break;

    // AYUV format
    case QVideoFrameFormat::Format_AYUV:
    case QVideoFrameFormat::Format_AYUV_Premultiplied:
#if Q_BYTE_ORDER == Q_LITTLE_ENDIAN
        result.format = ZXing::ImageFormat::Lum;
        result.pixelStride = 4;
        result.pixelOffset = 3;  // Y is last byte in AYUV (little endian)
#else
        result.format = ZXing::ImageFormat::Lum;
        result.pixelStride = 4;
        result.pixelOffset = 2;  // Y position in big endian
#endif
        break;

    // Grayscale formats
    case QVideoFrameFormat::Format_Y8:
        result.format = ZXing::ImageFormat::Lum;
        break;
    case QVideoFrameFormat::Format_Y16:
        result.format = ZXing::ImageFormat::Lum;
        result.pixelStride = 2;
        result.pixelOffset = 1;  // Take high byte
        break;

    // GPU texture format - cannot be processed on CPU
    case QVideoFrameFormat::Format_SamplerExternalOES:
    case QVideoFrameFormat::Format_SamplerRect:
        // These are GPU-only formats, we'll try toImage() fallback
        result.format = ZXing::ImageFormat::None;
        break;

    default:
        result.format = ZXing::ImageFormat::None;
        break;
    }

    // Get frame data
    if (result.format != ZXing::ImageFormat::None) {
        result.data = frame.bits(0) + result.pixelOffset;
        result.width = frame.width();
        result.height = frame.height();
        result.bytesPerLine = frame.bytesPerLine(0);
        result.valid = (result.data != nullptr && result.width > 0 && result.height > 0);
    }
#endif

    return result;
}

ZXing::ImageView FrameConverter::toImageView(const FrameData& data)
{
    if (!data.valid) {
        return ZXing::ImageView(nullptr, 0, 0, ZXing::ImageFormat::None);
    }

    return ZXing::ImageView(
        data.data,
        data.width,
        data.height,
        data.format,
        data.bytesPerLine,
        data.pixelStride
    );
}

ZXing::Barcodes FrameConverter::readBarcodes(const QVideoFrame& frame,
                                              const ZXing::ReaderOptions& options)
{
    if (!frame.isValid()) {
        return {};
    }

    // Make a copy to get non-const access for mapping
    QVideoFrame mappedFrame = frame;
    
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    if (!mappedFrame.map(QVideoFrame::ReadOnly)) {
        qWarning() << LOG_TAG << "Failed to map video frame";
        return {};
    }
    QScopeGuard unmapGuard([&mappedFrame]() { mappedFrame.unmap(); });

    // Try direct conversion first
    FrameData data = convert(mappedFrame);
    
    if (data.valid) {
        ZXing::ImageView imageView = toImageView(data);
        return ZXing::ReadBarcodes(imageView, options);
    }
    
    // Fallback: try toImage() for unsupported formats
    // Note: This may fail for GPU textures (SamplerExternalOES)
    QImage image = mappedFrame.toImage();
    if (!image.isNull()) {
        return readBarcodes(image, options);
    }
    
    // Log format for debugging
    static bool formatLogged = false;
    if (!formatLogged) {
        qWarning() << LOG_TAG << "Unsupported video frame format:" 
                   << static_cast<int>(mappedFrame.pixelFormat());
        formatLogged = true;
    }
#endif

    return {};
}

ZXing::ImageFormat FrameConverter::imageFormatFromQImage(const QImage& img)
{
    switch (img.format()) {
    case QImage::Format_ARGB32:
    case QImage::Format_RGB32:
#if Q_BYTE_ORDER == Q_LITTLE_ENDIAN
        return ZXing::ImageFormat::BGRA;
#else
        return ZXing::ImageFormat::ARGB;
#endif
    case QImage::Format_RGB888:
        return ZXing::ImageFormat::RGB;
    case QImage::Format_RGBX8888:
    case QImage::Format_RGBA8888:
        return ZXing::ImageFormat::RGBA;
    case QImage::Format_Grayscale8:
        return ZXing::ImageFormat::Lum;
    default:
        return ZXing::ImageFormat::None;
    }
}

ZXing::Barcodes FrameConverter::readBarcodes(const QImage& image,
                                              const ZXing::ReaderOptions& options)
{
    if (image.isNull()) {
        return {};
    }

    ZXing::ImageFormat format = imageFormatFromQImage(image);
    
    if (format != ZXing::ImageFormat::None) {
        ZXing::ImageView imageView(
            image.bits(),
            image.width(),
            image.height(),
            format,
            static_cast<int>(image.bytesPerLine())
        );
        return ZXing::ReadBarcodes(imageView, options);
    }

    // Convert to supported format
    QImage converted = image.convertToFormat(QImage::Format_Grayscale8);
    if (converted.isNull()) {
        converted = image.convertToFormat(QImage::Format_RGBA8888);
    }
    
    if (!converted.isNull()) {
        format = imageFormatFromQImage(converted);
        ZXing::ImageView imageView(
            converted.bits(),
            converted.width(),
            converted.height(),
            format,
            static_cast<int>(converted.bytesPerLine())
        );
        return ZXing::ReadBarcodes(imageView, options);
    }

    return {};
}

} // namespace DapQrScanner

