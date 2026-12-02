#include <stdio.h>
#include "image_io.h"


int High_Pass_Filter(unsigned char image[MAX_HEIGHT][MAX_WIDTH],int width, int height){

int ImageRow,ImageColumn,Searchrow,SearchColumn,total;
    int Search[3][3];
    int filter[3][3];
    unsigned char outputimage[MAX_HEIGHT][MAX_WIDTH];
    //Declares all filter array values 3x3

     filter[0][0] = -1;
     filter[0][1] =-1;
     filter[0][2] =-1;
     filter[1][0] =-1;
     filter[1][1] =8;
     filter[1][2] =-1;
     filter[2][0] =-1;
     filter[2][1] =-1;
     filter[2][2] =-1;
    // moves through the image left to right
    for (ImageRow=1;ImageRow<height;ImageRow++){

    // moves through image top to bottom
        for (ImageColumn=1;ImageColumn<width;ImageColumn++){

            //Moves through hte search area from left to right and top to bottom and copies what ever the current image values are
            for (Searchrow=0; Searchrow<3;Searchrow++){
                for (SearchColumn=0;SearchColumn<3;SearchColumn++){
                        // copies the current image pixels into the Search array
                    Search[Searchrow][SearchColumn] = image[ImageRow+Searchrow][ImageColumn+Searchrow];
                }
            }
        total=0;
    //moves through the search area and multiplies the filter
        for(Searchrow=0;Searchrow<3;Searchrow++){
            for(SearchColumn=0;SearchColumn<3;SearchColumn++){
                total = total+Search[Searchrow][SearchColumn]*filter[Searchrow][SearchColumn];
            }
        }
        // sets the limit for the image colors since grayscale runs from 0 to 255
        if(total<0){
            total=0;
        }
        if (total>255){
            total=255;
        }

        outputimage[ImageRow][ImageColumn]= total; // writes the output as whatever the total of the applied filter is

        }
    }
    // prints the output image
    if (!writeImage("output/highpassfilteredimage.png", outputimage, width, height)) {
        return 1;
    }
    return 0;
}
