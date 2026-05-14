package com.example.opencvkmp

actual object ImageProcessor {
    init {
        System.loadLibrary("opencv_processor")
    }

    actual fun process(imageBytes: ByteArray, filter: ImageFilter): ByteArray = when (filter) {
        ImageFilter.GRAYSCALE -> nativeGrayscale(imageBytes)
        ImageFilter.BLUR -> nativeBlur(imageBytes, 21)
        ImageFilter.EDGE_DETECTION -> nativeDetectEdges(imageBytes)
        ImageFilter.THRESHOLD -> nativeThreshold(imageBytes)
        ImageFilter.HISTOGRAM_EQ -> nativeEqualizeHistogram(imageBytes)
        ImageFilter.SEPIA -> nativeSepia(imageBytes)
        ImageFilter.SHARPEN -> nativeSharpen(imageBytes)
        ImageFilter.CARTOON -> nativeCartoon(imageBytes)
    } ?: imageBytes

    private external fun nativeGrayscale(imageBytes: ByteArray): ByteArray?
    private external fun nativeBlur(imageBytes: ByteArray, radius: Int): ByteArray?
    private external fun nativeDetectEdges(imageBytes: ByteArray): ByteArray?
    private external fun nativeThreshold(imageBytes: ByteArray): ByteArray?
    private external fun nativeEqualizeHistogram(imageBytes: ByteArray): ByteArray?
    private external fun nativeSepia(imageBytes: ByteArray): ByteArray?
    private external fun nativeSharpen(imageBytes: ByteArray): ByteArray?
    private external fun nativeCartoon(imageBytes: ByteArray): ByteArray?
}
