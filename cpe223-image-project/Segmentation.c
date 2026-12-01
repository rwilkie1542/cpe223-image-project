#include <stdio.h>
#include "image_io.h"

int Segmentation(unsigned char image[MAX_HEIGHT][MAX_WIDTH],int width, int height){
int k,i,j;
unsigned char outputimage[MAX_HEIGHT][MAX_WIDTH];
int centroid[3];
int distance[3];
int currentpixel;
int currentIteration=0;
int maximumIteration = 10;
//grayscale goes from 0 to 255
centroid[0]= 0;
centroid[1] = 127;
centroid[2] = 255;

int newcentroidtotal[3];
int centroidcount[3];
int centroidchanges=1;

// copies the base image to a output image to be rewritten
for ( i=0; i<height; i++){
    for (j = 0; j<width; j++){
            outputimage[i][j]= image[i][j];
    }
    }

for (currentIteration=0;currentIteration<maximumIteration; currentIteration++){

    centroidchanges=0;
        for (k=0; k<3;k++){// resets centroid count and centroid total

        centroidcount[k]=0;
        newcentroidtotal[k]=0;
        }

    for ( i=0; i<height; i++){
        for (j = 0; j<width; j++){

            currentpixel = image[i][j];

            for (k =0; k<3; k++){// cycles through the 3 centroids

                distance[k] = currentpixel-centroid[k];

                if (distance[k]<0){//takes the absolute value of the distance
                    distance[k]=distance[k]*-1;
                }
                }
    // if the distance from centroid 0 is the closes add it to the total and add 1 to the counter
        if (distance[0]<=distance[1]&& distance[0]<=distance[2]){
            newcentroidtotal[0] = newcentroidtotal[0]+currentpixel;
            centroidcount[0]= centroidcount[0]+1;

        }

    // if the distance from centroid 1 is the closes add it to the total and add 1 to the counter

        else if (distance[1]<=distance[0]&& distance[1]<=distance[2]){
            newcentroidtotal[1] = newcentroidtotal[1]+currentpixel;
            centroidcount[1]= centroidcount[1]+1;

        }

     // if the distance from centroid 2 is the closes add it to the total and add 1 to the counter

          else if (distance[2]<=distance[1]&& distance[2]<=distance[0]){
            newcentroidtotal[2] = newcentroidtotal[2]+currentpixel;
            centroidcount[2]= centroidcount[2]+1;

        }


            }
        }// end of moving through the image
        //gets the new centroid by averaging all pixels added to them
        for (k=0;k<3;k++){
            centroid[k]=newcentroidtotal[k]/centroidcount[k];
        }

        // adds the conditons for the while loop

}




for (i= 0; i <height; i++){
    for(j = 0; j<width; j++){

 currentpixel = image[i][j];

        for (k =0; k<3; k++){// cycles through the 3 centroids

            distance[k] = currentpixel-centroid[k];

            if (distance[k]<0){//takes the absolute value of the distance
                distance[k]=distance[k]*-1;
            }
            }
// if the distance from centroid 0 is the closes add it to the total and add 1 to the counter
    if (distance[0]<distance[1]&& distance[0]<distance[2]){
      outputimage[i][j] = centroid[0];


    }

// if the distance from centroid 1 is the closes add it to the total and add 1 to the counter

    else if (distance[1]<distance[0]&& distance[1]<distance[2]){
     outputimage[i][j] = centroid[1];

    }

 // if the distance from centroid 2 is the closes add it to the total and add 1 to the counter

      else if (distance[2]<distance[1]&& distance[2]<distance[0]){
     outputimage[i][j] = centroid[2];

    }

    }
}
if(!writeImage("output/segmented.png",outputimage,width,height)){
    return 1;
}
return 0;
}
