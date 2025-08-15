// Exercise 3: Cylinder calculation (volume and surface area)
#include <stdio.h>
#include <math.h>

#define PI 3.14159265359

void calculateCylinder(double diameter, double length, double *volume, double *surfaceArea) {
    double radius = diameter / 2.0;
    *volume = PI * radius * radius * length;
    *surfaceArea = 2 * PI * radius * (radius + length);
}

int main() {
    double diameter, length, volume, surfaceArea;
    char choice;
    
    do {
        printf("Enter cylinder diameter: ");
        scanf("%lf", &diameter);
        printf("Enter cylinder length: ");
        scanf("%lf", &length);
        
        if(diameter <= 0 || length <= 0) {
            printf("Please enter positive values.\n");
            continue;
        }
        
        calculateCylinder(diameter, length, &volume, &surfaceArea);
        
        printf("Cylinder Calculations:\n");
        printf("Diameter: %f\n", diameter);
        printf("Length: %f\n", length);
        printf("Volume: %f\n", volume);
        printf("Surface Area: %f\n", surfaceArea);
        
        printf("Do you want to calculate another cylinder? (y or n): ");
        scanf(" %c", &choice);
        
    } while(choice == 'y' || choice == 'Y');
    
    printf("Program terminated.\n");
    return 0;
} 