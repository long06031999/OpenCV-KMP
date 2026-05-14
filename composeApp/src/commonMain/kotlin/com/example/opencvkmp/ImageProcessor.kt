package com.example.opencvkmp

enum class ImageFilter(val label: String) {
    GRAYSCALE("Grayscale"),
    BLUR("Blur"),
    EDGE_DETECTION("Edges"),
    THRESHOLD("Threshold"),
    HISTOGRAM_EQ("Enhance"),
    SEPIA("Sepia"),
    SHARPEN("Sharpen"),
    CARTOON("Cartoon"),
}

expect object ImageProcessor {
    fun process(imageBytes: ByteArray, filter: ImageFilter): ByteArray
}
