# DapQrScanner Module

Cross-platform barcode and QR code scanning module for Qt6 applications.

## Features

- **Pure C++/Qt** - No native code required (no Java, no Objective-C)
- **Cross-platform** - Works on Android, iOS, and Desktop
- **Real-time scanning** - Process camera frames efficiently
- **Multiple formats** - QR codes, barcodes (Code128, EAN, etc.)
- **ZXing backend** - Industry-standard barcode detection
- **QML integration** - Easy to use from QML with `QML_ELEMENT`
- **Thread-safe** - Background processing with `QThreadPool`

## Architecture

```
┌─────────────────────────────────────────────────────┐
│                     QML Layer                        │
├─────────────────────────────────────────────────────┤
│  Camera + CaptureSession + VideoOutput              │
│                     │                                │
│                     ▼                                │
│  DapBarcodeReader { videoSink: videoOutput.videoSink }
│         │                                            │
│         ▼                                            │
│  onBarcodeFound: (barcode) => { ... }               │
└─────────────────────────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────┐
│                    C++ Layer                         │
├─────────────────────────────────────────────────────┤
│  DapBarcodeReader                                    │
│  ├── QVideoSink → videoFrameChanged                 │
│  ├── QThreadPool (background processing)            │
│  └── FrameConverter → ZXing::ReadBarcodes           │
│                                                      │
│  DapFrameConverter                                   │
│  ├── QVideoFrame → ZXing::ImageView                 │
│  ├── Handles YUV/NV12/RGB/RGBA formats              │
│  └── Proper stride/offset for packed formats        │
└─────────────────────────────────────────────────────┘
```

## Components

### DapBarcodeReader

Main QML component for real-time barcode detection.

```cpp
class DapBarcodeReader : public QObject {
    Q_PROPERTY(QVideoSink* videoSink ...)
    Q_PROPERTY(int formats ...)
    Q_PROPERTY(bool tryHarder ...)
    Q_PROPERTY(bool tryRotate ...)
    Q_PROPERTY(bool active ...)
    Q_PROPERTY(int cooldownMs ...)
    
signals:
    void barcodeFound(const Barcode& barcode);
    void scanFailed();
    void errorOccurred(const QString& error);
    
public slots:
    Barcode decodeFromFile(const QString& path);
    Barcode decodeFromImage(const QImage& image);
};
```

### DapBarcode

Result type containing decoded barcode data.

```cpp
class Barcode {
    Q_PROPERTY(bool isValid ...)
    Q_PROPERTY(QString text ...)
    Q_PROPERTY(QByteArray bytes ...)
    Q_PROPERTY(BarcodeFormat format ...)
    Q_PROPERTY(QString formatName ...)
    Q_PROPERTY(Position position ...)
};
```

### DapFrameConverter

Converts video frames to ZXing format. Handles all common camera formats:
- YUV planar: YUV420P, NV12, NV21, YV12
- RGB: ARGB, RGBA, BGRA
- Packed YUV: YUYV, UYVY
- Grayscale: Y8, Y16

## QML Usage

### Basic Scanner

```qml
import QtQuick
import QtMultimedia
import DapQrScanner 1.0

Item {
    // Camera setup
    Camera {
        id: camera
        active: true
        focusMode: Camera.FocusModeAutoNear
    }
    
    CaptureSession {
        camera: camera
        videoOutput: videoOutput
    }
    
    VideoOutput {
        id: videoOutput
        anchors.fill: parent
    }
    
    // Barcode reader
    DapBarcodeReader {
        id: barcodeReader
        videoSink: videoOutput.videoSink
        formats: DapQrScanner.QRCode
        cooldownMs: 2000  // 2 seconds between scans
        
        onBarcodeFound: (barcode) => {
            console.log("Found:", barcode.text)
            console.log("Format:", barcode.formatName)
        }
        
        onErrorOccurred: (error) => {
            console.error("Error:", error)
        }
    }
    
    // Toggle scanning
    Button {
        text: barcodeReader.active ? "Pause" : "Scan"
        onClicked: barcodeReader.active = !barcodeReader.active
    }
}
```

### Decode from Image File

```qml
Button {
    text: "Scan from Gallery"
        onClicked: {
        var barcode = barcodeReader.decodeFromFile("/path/to/image.png")
        if (barcode.isValid) {
            console.log("Decoded:", barcode.text)
        }
    }
}
```

### Multiple Barcode Formats

```qml
DapBarcodeReader {
    // QR codes + 1D barcodes
    formats: DapQrScanner.QRCode | DapQrScanner.Code128 | DapQrScanner.EAN13
    
    // Or all matrix codes
    formats: DapQrScanner.MatrixCodes
    
    // Or all linear codes
    formats: DapQrScanner.LinearCodes
}
```

## C++ Usage

### Initialize in main()

```cpp
#include <DapBarcodeReader.h>

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    
    // Register QML types
    DapQrScanner::registerQmlTypes();
    
    QQmlApplicationEngine engine;
    engine.load(QUrl("qrc:/main.qml"));
    
    return app.exec();
}
```

### Direct C++ Usage

```cpp
#include <DapBarcodeReader.h>
#include <DapFrameConverter.h>

// Decode from image
QImage image("/path/to/qr.png");
ZXing::ReaderOptions options;
options.setFormats(ZXing::BarcodeFormat::QRCode);

auto barcodes = DapQrScanner::FrameConverter::readBarcodes(image, options);
if (!barcodes.empty()) {
    QString text = QString::fromStdString(barcodes[0].text());
}
```

## Build Configuration

### CMakeLists.txt

```cmake
find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Multimedia)

add_subdirectory(cellframe-ui-sdk/qrscanner)

target_link_libraries(your_app PRIVATE
    dap-qrscanner
)
```

## Platform Notes

### Android

- Uses Qt Multimedia backend (no native Java code)
- Camera permission handled via Qt6 `QCameraPermission`
- Supports all common camera formats (NV21, YUV420P, etc.)

### iOS

- Uses Qt Multimedia backend (no native Objective-C code)
- Camera permission via Qt6 `QCameraPermission`
- Add `NSCameraUsageDescription` to Info.plist

### Desktop

- Camera scanning works if Qt Multimedia is available
- File/image decoding always works

## Performance Tips

1. **Keep `tryHarder` and `tryRotate` OFF** for real-time scanning
2. **Use `cooldownMs`** to prevent duplicate detections
3. **Set `active = false`** when not scanning to save CPU
4. **Use `tryDownscale = true`** for high-resolution cameras

## Dependencies

- Qt6::Core
- Qt6::Gui
- Qt6::Qml
- Qt6::Multimedia
- ZXing::ZXing (bundled)

## License

GNU General Public License - DeM Labs Inc.
