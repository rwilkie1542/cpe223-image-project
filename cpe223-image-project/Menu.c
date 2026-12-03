#include <stdio.h>
#include "Menu.h"
#include "Low_Pass_Filter.h"
#include "High_Pass_Filter.h"
#include "Histogram_Equalization.h"
#include "Segmentation.h"
int Menu(unsigned char image[][MAX_WIDTH], int width, int height){

    int choice = -1;

    // Show menu.
    while(choice != 0){
        printf("Image Processing Menu\n");
        printf("1. Low-pass filter\n");
        printf("2. High-pass filter\n");
        printf("3. Histogram equalization\n");
        printf("4. Segmentation using 1D K-Means\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Run the filter the user picked.
        if(choice == 1){
            Low_Pass_Filter(image, width, height);
        }
        else if(choice == 2){
            High_Pass_Filter(image, width, height);
        }
        else if(choice == 3){
            Histogram_Equalization(image, width, height);
        }
        else if (choice == 4){
            Segmentation( image, width, height);
        }
        else if(choice != 0){
            printf("Choose 0, 1, 2, 3, 4.\n");
        }
    }

}
