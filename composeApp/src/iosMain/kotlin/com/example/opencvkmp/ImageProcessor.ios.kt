package com.example.opencvkmp

import com.example.opencvkmp.cinterop.opencvApplyBlur
import com.example.opencvkmp.cinterop.opencvApplySepia
import com.example.opencvkmp.cinterop.opencvApplyThreshold
import com.example.opencvkmp.cinterop.opencvCartoonEffect
import com.example.opencvkmp.cinterop.opencvConvertToGrayscale
import com.example.opencvkmp.cinterop.opencvDetectEdges
import com.example.opencvkmp.cinterop.opencvEqualizeHistogram
import com.example.opencvkmp.cinterop.opencvFreeBuffer
import com.example.opencvkmp.cinterop.opencvSharpen
import kotlinx.cinterop.*
import platform.posix.memcpy
import platform.posix.size_tVar

actual object ImageProcessor {
    @OptIn(ExperimentalForeignApi::class)
    actual fun process(imageBytes: ByteArray, filter: ImageFilter): ByteArray {
        if (imageBytes.isEmpty()) return imageBytes
        return when (filter) {
            ImageFilter.GRAYSCALE -> callBridge(imageBytes) { d, s, o ->
                opencvConvertToGrayscale(
                    d,
                    s,
                    o
                )
            }

            ImageFilter.BLUR -> callBridge(imageBytes) { d, s, o -> opencvApplyBlur(d, s, 21, o) }
            ImageFilter.EDGE_DETECTION -> callBridge(imageBytes) { d, s, o ->
                opencvDetectEdges(
                    d,
                    s,
                    o
                )
            }

            ImageFilter.THRESHOLD -> callBridge(imageBytes) { d, s, o ->
                opencvApplyThreshold(
                    d,
                    s,
                    o
                )
            }

            ImageFilter.HISTOGRAM_EQ -> callBridge(imageBytes) { d, s, o ->
                opencvEqualizeHistogram(
                    d,
                    s,
                    o
                )
            }

            ImageFilter.SEPIA -> callBridge(imageBytes) { d, s, o -> opencvApplySepia(d, s, o) }
            ImageFilter.SHARPEN -> callBridge(imageBytes) { d, s, o -> opencvSharpen(d, s, o) }
            ImageFilter.CARTOON -> callBridge(imageBytes) { d, s, o ->
                opencvCartoonEffect(
                    d,
                    s,
                    o
                )
            }
        }
    }
}

@OptIn(ExperimentalForeignApi::class)
private fun callBridge(
    imageBytes: ByteArray,
    fn: (CValuesRef<UByteVar>?, ULong, CPointer<size_tVar>?) -> CPointer<UByteVar>?
): ByteArray = memScoped {
    val sizePtr = alloc<size_tVar>()
    val resultPtr = imageBytes.usePinned { pinned ->
        fn(pinned.addressOf(0).reinterpret(), imageBytes.size.convert(), sizePtr.ptr)
    }
    val size = sizePtr.value
    if (resultPtr == null || size == 0uL) return@memScoped imageBytes.copyOf()
    val out = ByteArray(size.toInt())
    out.usePinned { memcpy(it.addressOf(0), resultPtr, size) }
    opencvFreeBuffer(resultPtr)
    out
}
