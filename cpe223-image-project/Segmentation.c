#include <stdio.h>
#include "image_io.h"

int Segmentation(unsigned char image[MAX_HEIGHT][MAX_WIDTH],int width, int height){
int k,i,j;
unsigned char outputimage[MAX_HEIGHT][MAX_WIDTH];
int centroid[5];
int currentpixel;
int currentIteration=0;
int maximumIteration = 10;
//grayscale goes from 0 to 255
centroid[0]= 0;
centroid[1] = 127;
centroid[2] = 255;
centroid[3] =63;
centroid[4] =191;

int numbercentroids;
//asks for the number of centroids
printf("insert number of centroids max 5\n");
scanf("%d", &numbercentroids);


int distance[numbercentroids];
int newcentroidtotal[numbercentroids];
int centroidcount[numbercentroids];
int centroidchanges=1;
int closestmatch;
int minimumDistance;



// copies the base image to a output image to be rewritten
for ( i=0; i<height; i++){
    for (j = 0; j<width; j++){
            outputimage[i][j]= image[i][j];
    }
    }

for (currentIteration=0;currentIteration< maximumIteration; currentIteration++){// sets a maximum number of iterations

    centroidchanges=0;
        for (k=0; k<numbercentroids;k++){// resets centroid count and centroid total

        centroidcount[k]=0;
        newcentroidtotal[k]=0;
        }

    for ( i=0; i<height; i++){//moves through the image array
        for (j = 0; j<width; j++){

        // saves the current images pixel as currentpixel
            currentpixel = image[i][j];


            // resets the values
            closestmatch=0;
            minimumDistance = 1000;



            for (k =0; k<numbercentroids; k++){// cycles through the  centroids

                distance[k] = currentpixel-centroid[k];

                if (distance[k]<0){//takes the absolute value of the distance
                    distance[k]=distance[k]*-1;
                }

//  if new closest distance assign it to minimum distance and save which centroid it was
                if (distance [k]<minimumDistance){

                    minimumDistance = distance[k];

                    closestmatch = k;
                }
                }
// adds whatver the previous closestmatch was to the centroid total and centroid count for it to make a new average in the step after
                    newcentroidtotal[closestmatch]= currentpixel+newcentroidtotal[closestmatch];
                    centroidcount[closestmatch] = centroidcount[closestmatch]+1;


            }
        }// end of moving through the image




        //gets the new centroid by averaging all pixels added to them
        for (k=0;k<numbercentroids;k++){
                if(centroidcount[k]>0){
            centroid[k]=newcentroidtotal[k]/centroidcount[k];
        }
        }


}




for (i= 0; i <height; i++){
    for(j = 0; j<width; j++){

 currentpixel = image[i][j];
closestmatch = 0;
minimumDistance = 1000;
        for (k =0; k<numbercentroids; k++){// cycles through the  centroids

                distance[k] = currentpixel-centroid[k];

                if (distance[k]<0){//takes the absolute value of the distance
                    distance[k]=distance[k]*-1;
                }


                if (distance [k]<minimumDistance){ //  if new closest distance assign it to minimum distance and save which centroid it was

                    minimumDistance = distance[k];

                    closestmatch = k;
                }
                }
     outputimage[i][j] = centroid[closestmatch];
    // assigns the closest centroid to the output image


            }
    }// end of moving through the image

if(!writeImage("output/segmented.png",outputimage,width,height)){
    return 1;
}
return 0;
}
