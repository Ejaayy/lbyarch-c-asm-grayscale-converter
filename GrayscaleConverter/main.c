
#define _CRT_SECURE_NO_WARNINGS
///Allow standard C functions like scanf() without displaying Microsoft's security warnings.

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
#include <windows.h>
#include "grayscale.h"

#define TRIALS 30
#define MAX_PIXELS 1000000

//Helper Functions

// Check if the assembly output matches the C calculation
int check_results(uint8_t input[], double output[], int count) {

    for (int i = 0; i < count; i++) {

        // Calculate the expected grayscale value using C
        double expected = (double)input[i] / 255.0;

        // Calculate the difference between C and assembly results
        double difference = fabs(output[i] - expected);

        // Reject results outside the tolerance, including NaN
        if (!(difference <= 0.000000000001)) {
            printf("FAILED at pixel %d\n", i + 1);
            printf("Expected: %.12f, Got: %.12f\n", expected, output[i]);
            return 0;
        }
    }

    printf("Correctness Check: PASSED (%d/%d pixels)\n", count, count);
    return 1;
}


// Benchmark the assembly function for a given image size
int benchmark(int height, int width, int repeats) {

    int count = height * width;

    // Allocate memory for the image
    uint8_t* input = malloc(count * sizeof(uint8_t));
    double* output = malloc(count * sizeof(double));

    if (input == NULL || output == NULL) {
        printf("Memory allocation failed.\n");
        free(input);
        free(output);
        return 0;
    }

    // Generate random pixel values
    for (int i = 0; i < count; i++) {
        input[i] = rand() % 256;
    }

    // Windows high-resolution timer variables
    LARGE_INTEGER frequency, start, end;

    QueryPerformanceFrequency(&frequency);

    double total_ms = 0.0;

    // Run once before timing to warm up the function
    imgCvtGrayIntToDouble(input, output, count);

    // Perform 30 timing trials
    for (int trial = 0; trial < TRIALS; trial++) {

        QueryPerformanceCounter(&start);

        // Repeat calls to get a more stable measurement
        for (int r = 0; r < repeats; r++) {
            imgCvtGrayIntToDouble(input, output, count);
        }

        QueryPerformanceCounter(&end);

        // Convert timer ticks into milliseconds
        double elapsed_ms =
            (double)(end.QuadPart - start.QuadPart) * 1000.0
            / frequency.QuadPart;

        // Calculate the time for one assembly call
        total_ms += elapsed_ms / repeats;
    }

    // Calculate average execution time
    double average_ms = total_ms / TRIALS;

    printf("\nImage Size: %d x %d\n", height, width);
    printf("Number of Pixels: %d\n", count);
    printf("Trials: %d\n", TRIALS);
    printf("Average ASM Execution Time: %.6f ms\n", average_ms);

    // Check correctness outside the timing section
    int correct = check_results(input, output, count);

    free(input);
    free(output);

    return correct;
}


int main(void) {

    int height, width, count;
    int mode;

    // Initialize the random number generator
    srand((unsigned int)time(NULL));

    printf("=== Grayscale Image Converter ===\n");

    // Ask the user for image dimensions
    printf("Enter height and width: ");

    if (scanf("%d %d", &height, &width) != 2) {
        printf("Invalid dimensions.\n");
        return 1;
    }

    // Check valid dimensions and limit total pixels to 1 million
    if (height <= 0 || width <= 0 ||
        (long long)height * width > MAX_PIXELS) {
        printf("Invalid image size.\n");
        return 1;
    }

    // Calculate total number of pixels
    count = height * width;

    // Allocate memory for the input and output arrays
    uint8_t* input = malloc(count * sizeof(uint8_t));
    double* output = malloc(count * sizeof(double));

    if (input == NULL || output == NULL) {
        printf("Memory allocation failed.\n");
        free(input);
        free(output);
        return 1;
    }

    // Choose how to generate the input pixels
    printf("1 - Manual Input\n");
    printf("2 - Random Input\n");
    printf("Choose: ");

    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        printf("Invalid choice.\n");
        free(input);
        free(output);
        return 1;
    }

    if (mode == 1) {

        // Let the user enter the pixel values
        printf("Enter %d pixel values (0-255):\n", count);

        for (int i = 0; i < count; i++) {

            int pixel;

            if (scanf("%d", &pixel) != 1 ||
                pixel < 0 || pixel > 255) {
                printf("Invalid pixel value.\n");
                free(input);
                free(output);
                return 1;
            }

            // Store the integer pixel
            input[i] = (uint8_t)pixel;

            // Allow optional commas between pixel values
            if (i < count - 1) {
                scanf(" %*[,]");
            }
        }

    }
    else {

        // Generate random pixels between 0 and 255
        for (int i = 0; i < count; i++) {
            input[i] = rand() % 256;
        }

        printf("Random pixels generated.\n");
    }

    // Call the assembly function
    imgCvtGrayIntToDouble(input, output, count);

    // Display the converted pixels
    printf("\nConverted Grayscale Image:\n");

    if (count <= 100) {

        // Print the whole image for small sizes
        for (int i = 0; i < count; i++) {
            printf("%.2f ", output[i]);

            // Start a new row after every 'width' pixels
            if ((i + 1) % width == 0) {
                printf("\n");
            }
        }

    }
    else {

        // Only print the first 12 pixels for larger images
        for (int i = 0; i < 12; i++) {
            printf("%.2f ", output[i]);
        }

        printf("...\n");
    }

    printf("\n");

    // Check if the assembly output is correct
    int correct = check_results(input, output, count);

    free(input);
    free(output);

    if (!correct) {
        return 1;
    }

    // Required assembly performance benchmarks
    printf("\n=== PERFORMANCE BENCHMARKS ===\n");

    if (!benchmark(10, 10, 5000)) return 1;
    if (!benchmark(100, 100, 200)) return 1;
    if (!benchmark(1000, 1000, 5)) return 1;

    printf("\nAll tests completed successfully!\n");

    return 0;
}
