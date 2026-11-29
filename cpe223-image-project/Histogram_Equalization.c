#include "Histogram_Equalization.h"

// Store the equalized pixels in a separate array.
unsigned char equalized[MAX_HEIGHT][MAX_WIDTH];

int Histogram_Equalization(unsigned char image[][MAX_WIDTH], int width, int height){

    int row;
    int col;
    int shade;
    int histogram[256] = {0};
    int totalSoFar[256];
    int runningTotal = 0;
    int firstcount = 0;
    int totalPixels = width * height;

    // Go through the image and count how many pixels have each shade.
    // ex: histogram[50] counts pixels with shade 50.
    for(row = 0; row < height; ++row){
        for(col = 0; col < width; ++col){
            shade = image[row][col];
            histogram[shade] = histogram[shade] + 1;

        }
    }

    // Add up the counts from darkest to lightest.
    // ex: totalSoFar[50] counts all pixels with shade from 0 through 50.
    for(shade = 0; shade < 256; ++shade){
        runningTotal = runningTotal + histogram[shade];
        totalSoFar[shade] = runningTotal;

        // Save count for darkest shade in image.
        if(firstcount == 0 && runningTotal > 0){
            firstcount = runningTotal;
        }
    }

    // Go through image again and put new shades into equalized.
    for(row = 0; row < height; ++row){
        for (col = 0; col < width; ++col){
            shade = image[row][col];

            // If the whole image is the same shade copy it to avoid dividing by zero.
            if(firstcount == totalPixels){
                equalized[row][col] = shade;
            }
            // Subtract firstcount so the darkest shade is set to 0.
            // Scale the other counts so the brightest shade is set to 255.
            else{
                equalized[row][col] = (totalSoFar[shade] - firstcount) *255 / (totalPixels - firstcount);
            }
        }
    }
    // Return 1 if saving fails and 0 if it succeeds.
    if(!writeImage("output/equalized.png", equalized, width, height)){
        return 1;
    }
    return 0;

}
