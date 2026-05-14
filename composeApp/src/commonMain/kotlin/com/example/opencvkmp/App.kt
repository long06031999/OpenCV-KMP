package com.example.opencvkmp

import androidx.compose.foundation.Image
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.heightIn
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.safeContentPadding
import androidx.compose.foundation.lazy.LazyRow
import androidx.compose.foundation.lazy.items
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.verticalScroll
import androidx.compose.material3.Button
import androidx.compose.material3.Card
import androidx.compose.material3.CircularProgressIndicator
import androidx.compose.material3.FilterChip
import androidx.compose.material3.HorizontalDivider
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.rememberCoroutineScope
import androidx.compose.runtime.setValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.ImageBitmap
import androidx.compose.ui.layout.ContentScale
import androidx.compose.ui.unit.dp
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.launch
import kotlinx.coroutines.withContext

@Composable
fun App() {
    MaterialTheme {
        var originalBytes by remember { mutableStateOf<ByteArray?>(null) }
        var resultBytes by remember { mutableStateOf<ByteArray?>(null) }
        var activeFilter by remember { mutableStateOf<ImageFilter?>(null) }
        var isProcessing by remember { mutableStateOf(false) }
        val scope = rememberCoroutineScope()

        val imagePicker = rememberImagePickerLauncher { bytes ->
            originalBytes = bytes
            resultBytes = null
            activeFilter = null
        }

        Column(
            modifier = Modifier
                .fillMaxSize()
                .safeContentPadding()
                .verticalScroll(rememberScrollState())
                .padding(16.dp),
            horizontalAlignment = Alignment.CenterHorizontally,
            verticalArrangement = Arrangement.spacedBy(12.dp)
        ) {
            Text("OpenCV Filters", style = MaterialTheme.typography.headlineMedium)

            Button(onClick = { imagePicker.launch() }) {
                Text("Pick Image")
            }

            originalBytes?.let { bytes ->
                Text("Original", style = MaterialTheme.typography.labelLarge)
                ImageCard(bytes)

                Text("Filters", style = MaterialTheme.typography.labelLarge)
                LazyRow(
                    horizontalArrangement = Arrangement.spacedBy(8.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    items(ImageFilter.entries) { filter ->
                        FilterChip(
                            selected = activeFilter == filter,
                            onClick = {
                                if (!isProcessing) {
                                    activeFilter = filter
                                    scope.launch {
                                        isProcessing = true
                                        resultBytes = withContext(Dispatchers.Default) {
                                            runCatching {
                                                ImageProcessor.process(bytes, filter)
                                            }.getOrNull()
                                        }
                                        isProcessing = false
                                    }
                                }
                            },
                            label = { Text(filter.label) }
                        )
                    }
                }

                if (isProcessing) {
                    CircularProgressIndicator(modifier = Modifier.padding(8.dp))
                }

                resultBytes?.let { result ->
                    HorizontalDivider()
                    Text(
                        "Result: ${activeFilter?.label}",
                        style = MaterialTheme.typography.labelLarge
                    )
                    ImageCard(result)
                }
            }
        }
    }
}

@Composable
private fun ImageCard(bytes: ByteArray) {
    val bitmap: ImageBitmap? = remember(bytes) { bytes.toImageBitmap() }
    bitmap?.let {
        Card(modifier = Modifier.fillMaxWidth()) {
            Image(
                bitmap = it,
                contentDescription = null,
                contentScale = ContentScale.Fit,
                modifier = Modifier
                    .fillMaxWidth()
                    .heightIn(max = 320.dp)
            )
        }
    }
}
