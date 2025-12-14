# DapQrScanner Module

QR code scanning module for Cellframe applications.

## Features

- **Image Decoding** - Decode QR codes from image files
- **Camera Scanning** - Real-time QR scanning from camera (mobile only)
- **Abstract Interfaces** - Pluggable implementations via interfaces
- **ZXing Backend** - Uses ZXing-cpp library for QR detection
- **QML Integration** - QML_ELEMENT for easy use in QML

## Components

### 1. IDapQrDecoder (Interface)

Abstract interface for QR code decoding from images.

```cpp
class IDapQrDecoder {
public:
    virtual QString decodeFromFile(const QString& imagePath) = 0;
    virtual QString decodeFromImage(const QImage& image) = 0;
    virtual bool isAvailable() const = 0;
    virtual QString lastError() const = 0;
};
```

### 2. IDapQrCameraScanner (Interface)

Abstract interface for camera-based QR scanning.

```cpp
class IDapQrCameraScanner : public QObject {
public:
    virtual bool isScanning() const = 0;
    virtual bool hasPermission() const = 0;
    virtual bool isCameraEnabled() const = 0;
    virtual QString lastResult() const = 0;
    
    virtual void requestPermission() = 0;
    virtual void startScanning() = 0;
    virtual void stopScanning() = 0;
    virtual QString decodeFromImage(const QString& imagePath) = 0;
    virtual void openImagePicker() = 0;
    
signals:
    void scanningChanged();
    void permissionChanged();
    void qrCodeDetected(const QString& result);
    void errorOccurred(const QString& error);
};
```

### 3. DapQrDecoder (Implementation)

ZXing-based QR decoder implementation.

```cpp
#include "DapQrDecoder.h"

// Singleton access
QString result = DapQrDecoder::instance().decodeFromFile("/path/to/image.png");

// Or create instance
DapQrDecoder decoder;
QString result = decoder.decodeFromImage(qImage);
```

### 4. DapQrCameraScanner (Implementation)

Camera-based QR scanner for mobile platforms.

```cpp
#include "DapQrCameraScanner.h"

DapQrCameraScanner scanner;

// Request permission first
scanner.requestPermission();

// Start scanning when permission granted
connect(&scanner, &DapQrCameraScanner::permissionRequestCompleted,
        [&scanner](bool granted) {
    if (granted) {
        scanner.startScanning();
    }
});

// Handle detected QR codes
connect(&scanner, &DapQrCameraScanner::qrCodeDetected,
        [](const QString& result) {
    qDebug() << "QR detected:" << result;
});
```

## QML Usage

```qml
import QtQuick
import QtMultimedia

// Import the module (adjust path as needed)
// QrCameraScanner is registered as QML_ELEMENT

Item {
    // Camera setup
    Camera {
        id: camera
        active: scanner.scanning
    }
    
    VideoOutput {
        anchors.fill: parent
        source: camera
    }
    
    // QR Scanner
    QrCameraScanner {
        id: scanner
        videoSink: camera.videoSink
        
        onQrCodeDetected: function(result) {
            console.log("QR Code:", result)
            stopScanning()
        }
        
        onErrorOccurred: function(error) {
            console.error("Scanner error:", error)
        }
    }
    
    // Controls
    Button {
        text: scanner.scanning ? "Stop" : "Scan"
        onClicked: {
            if (scanner.scanning) {
                scanner.stopScanning()
            } else if (scanner.hasPermission) {
                scanner.startScanning()
            } else {
                scanner.requestPermission()
            }
        }
    }
    
    // Decode from gallery
    Button {
        text: "From Gallery"
        onClicked: scanner.openImagePicker()
    }
}
```

## Platform Support

| Feature | Android | iOS | Desktop |
|---------|---------|-----|---------|
| Image Decoding | ✅ | ✅ | ✅ |
| Camera Scanning | ✅ | ✅ | ❌ |
| Torch Control | ✅ | ✅ | ❌ |
| Image Picker | ✅ | ✅ | FileDialog |

## Build Configuration

Camera support is enabled via `CAMERA_SCANNER_ENABLED` define:

```cmake
# CMakeLists.txt
if(ANDROID OR IOS)
    target_compile_definitions(dap-qrscanner PUBLIC CAMERA_SCANNER_ENABLED)
endif()
```

## Dependencies

- Qt6::Core
- Qt6::Gui
- Qt6::Qml
- Qt6::Multimedia (mobile only)
- ZXing::ZXing

## License

GNU General Public License - DeM Labs Inc.

