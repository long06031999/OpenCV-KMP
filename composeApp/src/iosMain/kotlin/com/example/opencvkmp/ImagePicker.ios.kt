package com.example.opencvkmp

import androidx.compose.runtime.Composable
import androidx.compose.runtime.remember
import androidx.compose.ui.uikit.LocalUIViewController
import kotlinx.cinterop.ExperimentalForeignApi
import kotlinx.cinterop.addressOf
import kotlinx.cinterop.usePinned
import platform.Foundation.NSData
import platform.PhotosUI.PHPickerConfiguration
import platform.PhotosUI.PHPickerFilter
import platform.PhotosUI.PHPickerResult
import platform.PhotosUI.PHPickerViewController
import platform.PhotosUI.PHPickerViewControllerDelegateProtocol
import platform.UIKit.UIImage
import platform.UIKit.UIImagePNGRepresentation
import platform.UniformTypeIdentifiers.UTTypeImage
import platform.darwin.NSObject
import platform.darwin.dispatch_async
import platform.darwin.dispatch_get_main_queue
import platform.posix.memcpy

actual class ImagePickerLauncher(private val launchAction: () -> Unit) {
    actual fun launch() = launchAction()
}

@Composable
actual fun rememberImagePickerLauncher(
    onImagePicked: (ByteArray) -> Unit
): ImagePickerLauncher {
    val viewController = LocalUIViewController.current
    val delegate = remember { ImagePickerDelegate(onImagePicked) }

    return remember(viewController) {
        ImagePickerLauncher {
            val config = PHPickerConfiguration()
            config.filter = PHPickerFilter.imagesFilter()
            config.selectionLimit = 1

            val picker = PHPickerViewController(configuration = config)
            picker.delegate = delegate
            viewController.presentViewController(picker, animated = true, completion = null)
        }
    }
}

private class ImagePickerDelegate(
    private val onImagePicked: (ByteArray) -> Unit
) : NSObject(), PHPickerViewControllerDelegateProtocol {

    override fun picker(picker: PHPickerViewController, didFinishPicking: List<*>) {
        picker.dismissViewControllerAnimated(true, completion = null)

        @Suppress("UNCHECKED_CAST")
        val result = (didFinishPicking as List<PHPickerResult>).firstOrNull() ?: return

        result.itemProvider.loadDataRepresentationForTypeIdentifier(
            UTTypeImage.identifier
        ) { data, _ ->
            data ?: return@loadDataRepresentationForTypeIdentifier

            // Decode via UIKit (supports JPEG, HEIC, PNG, etc.) then re-encode as PNG.
            // This bypasses libjpeg entirely and avoids the "Wrong JPEG library version"
            // conflict in the OpenCV fat framework.
            val uiImage =
                UIImage.imageWithData(data) ?: return@loadDataRepresentationForTypeIdentifier
            val pngData =
                UIImagePNGRepresentation(uiImage) ?: return@loadDataRepresentationForTypeIdentifier
            val bytes = pngData.toByteArray()

            dispatch_async(dispatch_get_main_queue()) {
                onImagePicked(bytes)
            }
        }
    }
}

@OptIn(ExperimentalForeignApi::class)
private fun NSData.toByteArray(): ByteArray {
    val size = length.toInt()
    if (size == 0) return ByteArray(0)
    return ByteArray(size).also { bytes ->
        bytes.usePinned { pinned ->
            memcpy(pinned.addressOf(0), this.bytes, length)
        }
    }
}
