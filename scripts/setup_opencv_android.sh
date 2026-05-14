#!/usr/bin/env bash
# Downloads the OpenCV Android SDK and places it at <project-root>/opencv-android-sdk.
# The CMakeLists.txt in composeApp/src/androidMain/cpp/ looks for it there by default.
# Override the destination by setting OPENCV_ANDROID_SDK env var.

set -euo pipefail

OPENCV_VERSION="4.10.0"
PROJECT_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DEST="${OPENCV_ANDROID_SDK:-$PROJECT_ROOT/opencv-android-sdk}"

if [ -d "$DEST/sdk/native/jni/OpenCVConfig.cmake" ] || [ -f "$DEST/sdk/native/jni/OpenCVConfig.cmake" ]; then
    echo "OpenCV Android SDK already present at $DEST"
    exit 0
fi

ZIP="/tmp/opencv-android-${OPENCV_VERSION}.zip"
URL="https://github.com/opencv/opencv/releases/download/${OPENCV_VERSION}/opencv-${OPENCV_VERSION}-android-sdk.zip"

echo "Downloading OpenCV ${OPENCV_VERSION} for Android…"
curl -L --progress-bar "$URL" -o "$ZIP"

echo "Extracting…"
TMP_DIR="/tmp/opencv-android-extract-$$"
mkdir -p "$TMP_DIR"
unzip -q "$ZIP" -d "$TMP_DIR"
rm "$ZIP"

# The zip may extract to a folder named "OpenCV-android-sdk" or "opencv-X.Y.Z-android-sdk"
EXTRACTED=$(find "$TMP_DIR" -maxdepth 1 -type d | grep -v "^$TMP_DIR$" | head -1)
mkdir -p "$DEST"
mv "$EXTRACTED"/* "$DEST/"
rm -rf "$TMP_DIR"

echo ""
echo "Done. OpenCV Android SDK at: $DEST"
echo "CMake will find it automatically — no extra configuration needed."
