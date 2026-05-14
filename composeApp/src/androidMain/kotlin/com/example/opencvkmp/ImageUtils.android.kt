package com.example.opencvkmp

import android.graphics.BitmapFactory
import androidx.compose.ui.graphics.ImageBitmap
import androidx.compose.ui.graphics.asImageBitmap

private const val MAX_DIMENSION = 2048

actual fun ByteArray.toImageBitmap(): ImageBitmap? {
    val options = BitmapFactory.Options().apply { inJustDecodeBounds = true }
    BitmapFactory.decodeByteArray(this, 0, size, options)

    options.inSampleSize = calculateInSampleSize(options.outWidth, options.outHeight)
    options.inJustDecodeBounds = false

    return BitmapFactory.decodeByteArray(this, 0, size, options)?.asImageBitmap()
}

private fun calculateInSampleSize(width: Int, height: Int): Int {
    var sampleSize = 1
    while (width / sampleSize > MAX_DIMENSION || height / sampleSize > MAX_DIMENSION) {
        sampleSize *= 2
    }
    return sampleSize
}
