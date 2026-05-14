# OpenCVKmp

Kotlin Multiplatform (KMP) + Compose Multiplatform app tích hợp OpenCV qua native C++.

- **Android**: NDK + CMake, JNI
- **iOS**: Kotlin/Native cinterop, C++ bridge biên dịch bởi Xcode

Tính năng: chọn ảnh từ thư viện → áp dụng 8 filter OpenCV → hiển thị kết quả.

---

## Yêu cầu

| Công cụ               | Phiên bản        |
|-----------------------|------------------|
| Android Studio        | Hedgehog trở lên |
| Xcode                 | 16 trở lên       |
| JDK                   | 17 trở lên       |
| Android NDK           | 29.0.14206865    |
| CMake (Android)       | 3.22.1           |
| iOS Deployment Target | 14.0             |

> NDK và CMake cài qua **SDK Manager** trong Android Studio:
> `SDK Manager → SDK Tools → NDK (Side by side) + CMake`

---

## Cài đặt OpenCV SDK

Project cần 2 SDK riêng cho Android và iOS. Chạy script một lần duy nhất:

### Android

```bash
bash scripts/setup_opencv_android.sh
```

SDK được tải về `opencv-android-sdk/` ở thư mục gốc project.

### iOS

```bash
bash scripts/setup_opencv_ios.sh
```

Framework được tải về `opencv-ios/opencv2.framework`.

> Cả hai thư mục đã được thêm vào `.gitignore`, không commit SDK vào repo.

---

## Build Android

1. Mở project bằng **Android Studio**
2. Gradle sync tự động
3. Chạy app trên thiết bị hoặc emulator (ABI: `arm64-v8a` hoặc `x86_64`)

Không cần thêm bước nào — CMake tìm SDK tại `opencv-android-sdk/` tự động.

**Tuỳ chỉnh đường dẫn SDK** (nếu không muốn đặt ở thư mục gốc):

```bash
export OPENCV_ANDROID_SDK=/path/to/your/opencv-android-sdk
```

---

## Build iOS

> Chỉ hỗ trợ **thiết bị thật** (arm64). Simulator hiển thị ảnh gốc thay vì kết quả filter vì
`opencv2.framework` không có slice arm64-simulator.

### Bước 1 — Tải OpenCV framework (nếu chưa làm)

```bash
bash scripts/setup_opencv_ios.sh
```

### Bước 2 — Điền Team ID

Mở `iosApp/Configuration/Config.xcconfig`, điền Team ID của bạn:

```
TEAM_ID=XXXXXXXXXX
```

### Bước 3 — Mở Xcode và chạy

```bash
open iosApp/iosApp.xcodeproj
```

Chọn target là **thiết bị thật** → nhấn **Run**.

Xcode tự động:

- Gọi Gradle để build Kotlin framework (`ComposeApp.framework`)
- Compile `iosApp/iosApp/OpenCVBridge.cpp` như source file thông thường
- Link `opencv2.framework` + C++ runtime vào app binary

**Tuỳ chỉnh đường dẫn framework** (nếu không muốn đặt ở thư mục gốc):

```bash
export OPENCV_IOS_PATH=/path/to/directory/containing/opencv2.framework
```

---

## Cấu trúc project

```
OpenCVKmp/
├── scripts/
│   ├── setup_opencv_ios.sh          # Tải opencv2.framework
│   └── setup_opencv_android.sh      # Tải OpenCV Android SDK
│
├── opencv-ios/                      # (git-ignored) opencv2.framework ở đây
├── opencv-android-sdk/              # (git-ignored) Android SDK ở đây
│
├── composeApp/
│   └── src/
│       ├── commonMain/kotlin/
│       │   ├── App.kt               # UI: pick ảnh + filter chips
│       │   ├── ImageProcessor.kt    # expect + ImageFilter enum
│       │   ├── ImagePicker.kt       # expect
│       │   └── ImageUtils.kt        # expect ByteArray.toImageBitmap()
│       │
│       ├── androidMain/
│       │   ├── kotlin/
│       │   │   ├── ImageProcessor.android.kt   # actual, dispatch sang JNI
│       │   │   ├── ImagePicker.android.kt
│       │   │   └── ImageUtils.android.kt
│       │   └── cpp/
│       │       ├── CMakeLists.txt              # tìm OpenCV SDK, build shared lib
│       │       └── opencv_jni.cpp              # 8 JNI functions
│       │
│       ├── iosMain/kotlin/
│       │   ├── ImageProcessor.ios.kt           # actual, gọi C qua cinterop
│       │   ├── ImagePicker.ios.kt              # PHPickerViewController
│       │   └── ImageUtils.ios.kt               # Skia decode
│       │
│       └── nativeInterop/cinterop/
│           ├── opencv_bridge.def               # cinterop config
│           └── OpenCVBridge.h                  # C header → Kotlin bindings
│
└── iosApp/
    ├── Configuration/Config.xcconfig           # linker flags cho OpenCV
    └── iosApp/
        └── OpenCVBridge.cpp                    # C++ implementation, Xcode compile trực tiếp
```

---

## Filters OpenCV

| Filter    | Mô tả                     | OpenCV API                             |
|-----------|---------------------------|----------------------------------------|
| Grayscale | Chuyển ảnh sang đen trắng | `cvtColor(BGR2GRAY)`                   |
| Blur      | Làm mờ Gaussian           | `GaussianBlur` (kernel 21×21)          |
| Edges     | Phát hiện cạnh            | `Canny` (threshold 50/150)             |
| Threshold | Nhị phân hoá adaptive     | `adaptiveThreshold`                    |
| Enhance   | Tăng độ tương phản        | `equalizeHist` trên kênh Y (YCrCb)     |
| Sepia     | Hiệu ứng ảnh cổ điển      | `transform` với sepia matrix           |
| Sharpen   | Làm sắc nét               | `filter2D` với laplacian kernel        |
| Cartoon   | Hiệu ứng hoạt hình        | `bilateralFilter` + adaptive edge mask |

---

## Cách hoạt động

### Android

```
ImageProcessor.process(bytes, filter)
    → JNI call (opencv_jni.cpp)
    → cv::imdecode → xử lý → cv::imencode(".jpg")
    → ByteArray
```

### iOS

```
ImageProcessor.process(bytes, filter)
    → cinterop binding → C function (OpenCVBridge.cpp)
    → cv::imdecode → xử lý → cv::imencode(".png")
    → memcpy sang ByteArray → opencvFreeBuffer
```

> iOS dùng PNG thay JPEG để tránh xung đột `libjpeg` giữa OpenCV framework và iOS system.

### Luồng dữ liệu ảnh (iOS)

```
PHPicker → HEIC/JPEG raw data
    → UIImage.imageWithData()        ← UIKit decode (hỗ trợ HEIC)
    → UIImagePNGRepresentation()     ← re-encode thành PNG
    → ByteArray → OpenCVBridge.cpp  ← OpenCV xử lý
    → PNG bytes → Skia decode        ← hiển thị trong Compose
```

### Tại sao cần bước UIKit decode?

iPhone lưu ảnh ở định dạng HEIC, OpenCV không decode được HEIC. Ngoài ra OpenCV iOS bundled
`libjpeg` phiên bản 70 trong khi iOS system mong đợi phiên bản 62, gây crash khi decode JPEG trực
tiếp. Giải pháp: dùng UIKit decode ảnh (hỗ trợ HEIC, JPEG, PNG) rồi convert sang PNG trước khi
truyền cho OpenCV.

---

## Troubleshooting

**`opencv2/core.hpp` not found khi build iOS**
→ Chạy `bash scripts/setup_opencv_ios.sh` để tải framework về `opencv-ios/`.

**Undefined symbol `_opencvConvertToGrayscale` khi link iOS**
→ Kiểm tra `iosApp/Configuration/Config.xcconfig` có đúng đường dẫn `FRAMEWORK_SEARCH_PATHS` trỏ đến
thư mục chứa `opencv2.framework`.

**`OpenCV_DIR` not found khi build Android**
→ Chạy `bash scripts/setup_opencv_android.sh` để tải SDK về `opencv-android-sdk/`.

**Ảnh không hiển thị sau khi pick (iOS)**
→ Chắc chắn app đã được cấp quyền truy cập Photos. Thử chọn lại ảnh.
