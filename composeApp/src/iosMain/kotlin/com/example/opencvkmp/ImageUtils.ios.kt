package com.example.opencvkmp

import androidx.compose.ui.graphics.ImageBitmap
import androidx.compose.ui.graphics.toComposeImageBitmap
import org.jetbrains.skia.Image as SkiaImage

actual fun ByteArray.toImageBitmap(): ImageBitmap? = try {
    SkiaImage.makeFromEncoded(this).toComposeImageBitmap()
} catch (_: Exception) {
    null
}
