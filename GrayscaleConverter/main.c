#include <stdio.h>      // For printf()
#include <stdint.h>     // For uint8_t
#include <math.h>       // For fabs()
#include "grayscale.h"  // Assembly function declaration

int main(void) {

    // Sample grayscale image with 3 rows and 4 columns
    // Each pixel is an unsigned 8-bit integer (0-255)
    uint8_t input[] = {
        64, 89, 114, 84,
        140, 166, 191, 84,
        216, 242, 38, 84
    };

    // Array that will store the converted double values
    double output[12];

    // Call the assembly function to convert all 12 pixels
    imgCvtGrayIntToDouble(input, output, 12);

    // Assume all results are correct initially
    int correct = 1;

    // Loop through each pixel to verify the assembly output
    for (int i = 0; i < 12; i++) {

        // Calculate the expected output independently using C
        // Formula: grayscale double = integer pixel / 255.0
        double expected = (double)input[i] / 255.0;

        // Compare the assembly result against the C calculation
        // fabs() obtains the absolute difference
        // Allow a small tolerance for floating-point differences
        if (fabs(output[i] - expected) > 1e-12) {
            correct = 0; // Mark incorrect if values differ too much
        }

        // Print the converted pixel with 2 decimal places
        printf("%.2f ", output[i]);

        // After every 4 pixels, move to the next row
        if ((i + 1) % 4 == 0) {
            printf("\n");
        }
    }

    // Display whether all 12 pixels passed verification
    printf("\nCorrectness Check: %s\n",
        correct ? "PASSED" : "FAILED");

    // Return 0 if successful, 1 if incorrect
    return correct ? 0 : 1;
}