// Exercise 4: Minimum packaging box for 3 cuboids
#include <stdio.h>

typedef struct {
    double height;
    double width;
    double length;
} Cuboid;

void getCuboidDimensions(Cuboid *cuboid, int cuboidNumber) {
    printf("Enter dimensions for Cuboid %d:\n", cuboidNumber);
    printf("Height:");
    scanf("%lf", &(cuboid->height));
    printf("Width:");
    scanf("%lf", &(cuboid->width));
    printf("Length:");
    scanf("%lf", &(cuboid->length));
}

void calculateMinimumBox(Cuboid cuboids[], double *boxHeight, double *boxWidth, double *boxLength) {
    *boxHeight = 0;
    *boxWidth = 0;
    *boxLength = 0;
    
    // Calculate total height (sum of all heights)
    for(int i = 0; i < 3; i++) {
        *boxHeight += cuboids[i].height;
    }
    
    // Find maximum width and length
    for(int i = 0; i < 3; i++) {
        if(cuboids[i].width > *boxWidth) {
            *boxWidth = cuboids[i].width;
        }
        if(cuboids[i].length > *boxLength) {
            *boxLength = cuboids[i].length;
        }
    }
}

int main() {
    Cuboid cuboids[3];
    double boxHeight, boxWidth, boxLength;
    
    // Get dimensions for 3 cuboids
    for(int i = 0; i < 3; i++) {
        getCuboidDimensions(&cuboids[i], i + 1);
    }
    
    // Calculate minimum box size
    calculateMinimumBox(cuboids, &boxHeight, &boxWidth, &boxLength);
    
    // Display results
    printf("Minimum packaging box dimensions:\n");
    printf("Height: %.2f\n", boxHeight);
    printf("Width: %.2f\n", boxWidth);
    printf("Length: %.2f\n", boxLength);
    
    return 0;
} 