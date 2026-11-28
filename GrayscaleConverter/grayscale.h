#ifndef GRAYSCALE_H
#define GRAYSCALE_H

#include <stdint.h> // For uint8_t (8-bit unsigned integer)
#include <stddef.h> // For size_t (array size)

// Declare the assembly function so C can call it
void imgCvtGrayIntToDouble(
    const uint8_t* input, // Address of the input grayscale pixels
    double* output, // Address where converted pixels will be stored
    size_t count  // Total number of pixels (width * height)
);

#endif