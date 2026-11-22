#include <stdio.h>
#include "Low_Pass_Filter.h"

//Store the blurred pixels in a separate array.
unsigned char blurred[MAX_HEIGHT][MAX_WIDTH];

int Low_Pass_Filter(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height)
{
    int row;
    int col;
    int nearbyRow;
    int nearbyCol;
    int sum;

    // Pick one pixel at a time.
    for(row = 0; row < height; ++row){
        for(col = 0; col < width; ++col){
            sum = 0;

            //Visit the 3x3 box centered on this pixel.
            for(nearbyRow = row - 1; nearbyRow <= row + 1; ++nearbyRow){
                for(nearbyCol = col - 1; nearbyCol <= col + 1; ++nearbyCol){

                    //Add pixels inside the image. Outside counts as 0.
                    if(nearbyRow >= 0 && nearbyRow < height && nearbyCol >= 0 && nearbyCol < width){
                        sum = sum + image[nearbyRow][nearbyCol];
                    }
                }
            }
            // Divide by 9 to get new brightness.
            blurred[row][col] = sum / 9;
        }
    }
    // Return 1 if saving fails and 0 if it succeeds.
    if(!writeImage("output/blur.png", blurred, width, height)){
        return 1;
    }
    return 0;
}
