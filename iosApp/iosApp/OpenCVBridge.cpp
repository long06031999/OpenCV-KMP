#include "OpenCVBridge.h"
#include <cstdlib>

#if !TARGET_OS_SIMULATOR
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <vector>
#include <cstring>

static cv::Mat decodeInput(const uint8_t* data, size_t size) {
    std::vector<uint8_t> buf(data, data + size);
    return cv::imdecode(buf, cv::IMREAD_COLOR);
}

static uint8_t* encodeOutput(const cv::Mat& mat, size_t* outSize) {
    std::vector<uint8_t> buf;
    // PNG avoids the libjpeg version conflict bundled in the OpenCV iOS fat framework.
    if (!cv::imencode(".png", mat, buf)) return nullptr;
    uint8_t* result = static_cast<uint8_t*>(malloc(buf.size()));
    if (!result) return nullptr;
    memcpy(result, buf.data(), buf.size());
    *outSize = buf.size();
    return result;
}
#endif

extern "C" {

uint8_t *opencvConvertToGrayscale(const uint8_t *inputData, size_t inputSize, size_t *outputSize) {
    if (outputSize) *outputSize = 0;
#if TARGET_OS_SIMULATOR
    (void) inputData;
    (void) inputSize;
    return nullptr;
#else
    if (!inputData || inputSize == 0 || !outputSize) return nullptr;
    cv::Mat src = decodeInput(inputData, inputSize);
    if (src.empty()) return nullptr;
    cv::Mat gray;
    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    return encodeOutput(gray, outputSize);
#endif
}

uint8_t *opencvApplyBlur(const uint8_t *inputData, size_t inputSize, int radius, size_t *outputSize) {
    if (outputSize) *outputSize = 0;
#if TARGET_OS_SIMULATOR
    (void) inputData;
    (void) inputSize;
    (void) radius;
    return nullptr;
#else
    if (!inputData || inputSize == 0 || !outputSize) return nullptr;
    cv::Mat src = decodeInput(inputData, inputSize);
    if (src.empty()) return nullptr;
    int k = (radius % 2 == 0) ? radius + 1 : radius;
    if (k < 1) k = 1;
    cv::Mat blurred;
    cv::GaussianBlur(src, blurred, cv::Size(k, k), 0);
    return encodeOutput(blurred, outputSize);
#endif
}

uint8_t *opencvDetectEdges(const uint8_t *inputData, size_t inputSize, size_t *outputSize) {
    if (outputSize) *outputSize = 0;
#if TARGET_OS_SIMULATOR
    (void) inputData;
    (void) inputSize;
    return nullptr;
#else
    if (!inputData || inputSize == 0 || !outputSize) return nullptr;
    cv::Mat src = decodeInput(inputData, inputSize);
    if (src.empty()) return nullptr;
    cv::Mat gray;
    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    cv::GaussianBlur(gray, gray, cv::Size(5, 5), 0);
    cv::Mat edges;
    cv::Canny(gray, edges, 50, 150);
    return encodeOutput(edges, outputSize);
#endif
}

uint8_t *opencvApplyThreshold(const uint8_t *inputData, size_t inputSize, size_t *outputSize) {
    if (outputSize) *outputSize = 0;
#if TARGET_OS_SIMULATOR
    (void) inputData;
    (void) inputSize;
    return nullptr;
#else
    if (!inputData || inputSize == 0 || !outputSize) return nullptr;
    cv::Mat src = decodeInput(inputData, inputSize);
    if (src.empty()) return nullptr;
    cv::Mat gray;
    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    cv::Mat thresh;
    cv::adaptiveThreshold(gray, thresh, 255,
        cv::ADAPTIVE_THRESH_GAUSSIAN_C, cv::THRESH_BINARY, 11, 2);
    return encodeOutput(thresh, outputSize);
#endif
}

uint8_t *opencvEqualizeHistogram(const uint8_t *inputData, size_t inputSize, size_t *outputSize) {
    if (outputSize) *outputSize = 0;
#if TARGET_OS_SIMULATOR
    (void) inputData;
    (void) inputSize;
    return nullptr;
#else
    if (!inputData || inputSize == 0 || !outputSize) return nullptr;
    cv::Mat src = decodeInput(inputData, inputSize);
    if (src.empty()) return nullptr;
    cv::Mat ycrcb;
    cv::cvtColor(src, ycrcb, cv::COLOR_BGR2YCrCb);
    std::vector<cv::Mat> channels;
    cv::split(ycrcb, channels);
    cv::equalizeHist(channels[0], channels[0]);
    cv::merge(channels, ycrcb);
    cv::Mat result;
    cv::cvtColor(ycrcb, result, cv::COLOR_YCrCb2BGR);
    return encodeOutput(result, outputSize);
#endif
}

uint8_t *opencvApplySepia(const uint8_t *inputData, size_t inputSize, size_t *outputSize) {
    if (outputSize) *outputSize = 0;
#if TARGET_OS_SIMULATOR
    (void) inputData;
    (void) inputSize;
    return nullptr;
#else
    if (!inputData || inputSize == 0 || !outputSize) return nullptr;
    cv::Mat src = decodeInput(inputData, inputSize);
    if (src.empty()) return nullptr;
    cv::Mat floatSrc;
    src.convertTo(floatSrc, CV_32F);
    // Sepia kernel (row = output channel BGR, col = input channel BGR)
    cv::Mat kernel = (cv::Mat_<float>(3, 3) <<
        0.131f, 0.534f, 0.272f,
        0.168f, 0.686f, 0.349f,
        0.189f, 0.769f, 0.393f);
    cv::Mat sepia;
    cv::transform(floatSrc, sepia, kernel);
    sepia.convertTo(sepia, CV_8UC3);
    cv::threshold(sepia, sepia, 255, 255, cv::THRESH_TRUNC);
    return encodeOutput(sepia, outputSize);
#endif
}

uint8_t *opencvSharpen(const uint8_t *inputData, size_t inputSize, size_t *outputSize) {
    if (outputSize) *outputSize = 0;
#if TARGET_OS_SIMULATOR
    (void) inputData;
    (void) inputSize;
    return nullptr;
#else
    if (!inputData || inputSize == 0 || !outputSize) return nullptr;
    cv::Mat src = decodeInput(inputData, inputSize);
    if (src.empty()) return nullptr;
    cv::Mat kernel = (cv::Mat_<float>(3, 3) <<
         0, -1,  0,
        -1,  5, -1,
         0, -1,  0);
    cv::Mat sharpened;
    cv::filter2D(src, sharpened, -1, kernel);
    return encodeOutput(sharpened, outputSize);
#endif
}

uint8_t *opencvCartoonEffect(const uint8_t *inputData, size_t inputSize, size_t *outputSize) {
    if (outputSize) *outputSize = 0;
#if TARGET_OS_SIMULATOR
    (void) inputData;
    (void) inputSize;
    return nullptr;
#else
    if (!inputData || inputSize == 0 || !outputSize) return nullptr;
    cv::Mat src = decodeInput(inputData, inputSize);
    if (src.empty()) return nullptr;
    // Edge mask via adaptive threshold
    cv::Mat gray;
    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    cv::medianBlur(gray, gray, 5);
    cv::Mat edges;
    cv::adaptiveThreshold(gray, edges, 255,
        cv::ADAPTIVE_THRESH_MEAN_C, cv::THRESH_BINARY, 9, 9);
    // Color smoothing via bilateral filter
    cv::Mat color;
    cv::bilateralFilter(src, color, 9, 300, 300);
    // Combine edges with color
    cv::Mat edgesBGR;
    cv::cvtColor(edges, edgesBGR, cv::COLOR_GRAY2BGR);
    cv::Mat cartoon;
    cv::bitwise_and(color, edgesBGR, cartoon);
    return encodeOutput(cartoon, outputSize);
#endif
}

void opencvFreeBuffer(uint8_t *buffer) {
    free(buffer);
}

} // extern "C"
