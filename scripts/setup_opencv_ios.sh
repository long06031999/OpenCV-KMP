#!/usr/bin/env bash
# Downloads opencv2.framework for iOS.
# Gradle compiles the C++ bridge automatically when you build for iOS.
#
# Usage: bash scripts/setup_opencv_ios.sh
# Override destination: OPENCV_IOS_PATH=/my/path bash scripts/setup_opencv_ios.sh

set -euo pipefail

OPENCV_VERSION="4.10.0"
PROJECT_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
OPENCV_PATH="${OPENCV_IOS_PATH:-$PROJECT_ROOT/opencv-ios}"

if [ -d "$OPENCV_PATH/opencv2.framework" ]; then
    echo "opencv2.framework already present at $OPENCV_PATH"
    exit 0
fi

ZIP="/tmp/opencv-ios-${OPENCV_VERSION}.zip"
URL="https://github.com/opencv/opencv/releases/download/${OPENCV_VERSION}/opencv-${OPENCV_VERSION}-ios-framework.zip"

echo "Downloading OpenCV ${OPENCV_VERSION} for iOS…"
curl -L --progress-bar "$URL" -o "$ZIP"
mkdir -p "$OPENCV_PATH"
echo "Extracting…"
unzip -q "$ZIP" -d "$OPENCV_PATH"
rm "$ZIP"

echo ""
echo "Done. opencv2.framework at: $OPENCV_PATH"
echo "Gradle will compile the C++ bridge on next iOS build."
