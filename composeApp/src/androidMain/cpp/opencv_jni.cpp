#include <jni.h>
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <vector>

static cv::Mat decodeInput(JNIEnv *env, jbyteArray input) {
    jsize size = env->GetArrayLength(input);
    jbyte *bytes = env->GetByteArrayElements(input, nullptr);
    std::vector<uint8_t> buf(reinterpret_cast<uint8_t *>(bytes),
            reinterpret_cast<uint8_t *>(bytes) + size);
    env->ReleaseByteArrayElements(input, bytes, JNI_ABORT);
    return cv::imdecode(buf, cv::IMREAD_COLOR);
}

static jbyteArray encodeOutput(JNIEnv *env, const cv::Mat &mat) {
    std::vector<uint8_t> buf;
    if (!cv::imencode(".jpg", mat, buf)) return nullptr;
    jbyteArray result = env->NewByteArray(static_cast<jsize>(buf.size()));
    env->SetByteArrayRegion(result, 0, static_cast<jsize>(buf.size()),
            reinterpret_cast<const jbyte *>(buf.data()));
    return result;
}

extern "C" JNIEXPORT jbyteArray JNICALL
Java_com_example_opencvkmp_ImageProcessor_nativeGrayscale(
        JNIEnv *env, jobject, jbyteArray input) {
    cv::Mat src = decodeInput(env, input);
    if (src.empty()) return nullptr;
    cv::Mat gray;
    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    return encodeOutput(env, gray);
}

extern "C" JNIEXPORT jbyteArray JNICALL
Java_com_example_opencvkmp_ImageProcessor_nativeBlur(
        JNIEnv *env, jobject, jbyteArray input, jint radius) {
    cv::Mat src = decodeInput(env, input);
    if (src.empty()) return nullptr;
    int k = (radius % 2 == 0) ? radius + 1 : radius;
    if (k < 1) k = 1;
    cv::Mat blurred;
    cv::GaussianBlur(src, blurred, cv::Size(k, k), 0);
    return encodeOutput(env, blurred);
}

extern "C" JNIEXPORT jbyteArray JNICALL
Java_com_example_opencvkmp_ImageProcessor_nativeDetectEdges(
        JNIEnv *env, jobject, jbyteArray input) {
    cv::Mat src = decodeInput(env, input);
    if (src.empty()) return nullptr;
    cv::Mat gray;
    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    cv::GaussianBlur(gray, gray, cv::Size(5, 5), 0);
    cv::Mat edges;
    cv::Canny(gray, edges, 50, 150);
    return encodeOutput(env, edges);
}

extern "C" JNIEXPORT jbyteArray JNICALL
Java_com_example_opencvkmp_ImageProcessor_nativeThreshold(
        JNIEnv *env, jobject, jbyteArray input) {
    cv::Mat src = decodeInput(env, input);
    if (src.empty()) return nullptr;
    cv::Mat gray;
    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    cv::Mat thresh;
    cv::adaptiveThreshold(gray, thresh, 255,
            cv::ADAPTIVE_THRESH_GAUSSIAN_C, cv::THRESH_BINARY, 11, 2);
    return encodeOutput(env, thresh);
}

extern "C" JNIEXPORT jbyteArray JNICALL
Java_com_example_opencvkmp_ImageProcessor_nativeEqualizeHistogram(
        JNIEnv *env, jobject, jbyteArray input) {
    cv::Mat src = decodeInput(env, input);
    if (src.empty()) return nullptr;
    cv::Mat ycrcb;
    cv::cvtColor(src, ycrcb, cv::COLOR_BGR2YCrCb);
    std::vector<cv::Mat> channels;
    cv::split(ycrcb, channels);
    cv::equalizeHist(channels[0], channels[0]);
    cv::merge(channels, ycrcb);
    cv::Mat result;
    cv::cvtColor(ycrcb, result, cv::COLOR_YCrCb2BGR);
    return encodeOutput(env, result);
}

extern "C" JNIEXPORT jbyteArray JNICALL
Java_com_example_opencvkmp_ImageProcessor_nativeSepia(
        JNIEnv *env, jobject, jbyteArray input) {
    cv::Mat src = decodeInput(env, input);
    if (src.empty()) return nullptr;
    cv::Mat floatSrc;
    src.convertTo(floatSrc, CV_32F);
    cv::Mat kernel = (cv::Mat_<float>(3, 3) <<
                                            0.131f, 0.534f, 0.272f,
            0.168f, 0.686f, 0.349f,
            0.189f, 0.769f, 0.393f);
    cv::Mat sepia;
    cv::transform(floatSrc, sepia, kernel);
    sepia.convertTo(sepia, CV_8UC3);
    cv::threshold(sepia, sepia, 255, 255, cv::THRESH_TRUNC);
    return encodeOutput(env, sepia);
}

extern "C" JNIEXPORT jbyteArray JNICALL
Java_com_example_opencvkmp_ImageProcessor_nativeSharpen(
        JNIEnv *env, jobject, jbyteArray input) {
    cv::Mat src = decodeInput(env, input);
    if (src.empty()) return nullptr;
    cv::Mat kernel = (cv::Mat_<float>(3, 3) <<
                                            0, -1, 0,
            -1, 5, -1,
            0, -1, 0);
    cv::Mat sharpened;
    cv::filter2D(src, sharpened, -1, kernel);
    return encodeOutput(env, sharpened);
}

extern "C" JNIEXPORT jbyteArray JNICALL
Java_com_example_opencvkmp_ImageProcessor_nativeCartoon(
        JNIEnv *env, jobject, jbyteArray input) {
    cv::Mat src = decodeInput(env, input);
    if (src.empty()) return nullptr;
    cv::Mat gray;
    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    cv::medianBlur(gray, gray, 5);
    cv::Mat edges;
    cv::adaptiveThreshold(gray, edges, 255,
            cv::ADAPTIVE_THRESH_MEAN_C, cv::THRESH_BINARY, 9, 9);
    cv::Mat color;
    cv::bilateralFilter(src, color, 9, 300, 300);
    cv::Mat edgesBGR;
    cv::cvtColor(edges, edgesBGR, cv::COLOR_GRAY2BGR);
    cv::Mat cartoon;
    cv::bitwise_and(color, edgesBGR, cartoon);
    return encodeOutput(env, cartoon);
}
