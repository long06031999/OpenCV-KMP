#pragma once
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// All functions accept PNG/JPEG bytes and return PNG bytes.
// Caller must free the returned pointer with opencvFreeBuffer().
// Returns nullptr on failure.

uint8_t* opencvConvertToGrayscale(const uint8_t* inputData, size_t inputSize, size_t* outputSize);
uint8_t* opencvApplyBlur(const uint8_t* inputData, size_t inputSize, int radius, size_t* outputSize);
uint8_t* opencvDetectEdges(const uint8_t* inputData, size_t inputSize, size_t* outputSize);
uint8_t* opencvApplyThreshold(const uint8_t* inputData, size_t inputSize, size_t* outputSize);
uint8_t* opencvEqualizeHistogram(const uint8_t* inputData, size_t inputSize, size_t* outputSize);
uint8_t* opencvApplySepia(const uint8_t* inputData, size_t inputSize, size_t* outputSize);
uint8_t* opencvSharpen(const uint8_t* inputData, size_t inputSize, size_t* outputSize);
uint8_t* opencvCartoonEffect(const uint8_t* inputData, size_t inputSize, size_t* outputSize);
void     opencvFreeBuffer(uint8_t* buffer);

#ifdef __cplusplus
}
#endif
