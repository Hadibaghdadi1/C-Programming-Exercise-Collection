#include <stdio.h>
#include <math.h>

// Point structure definition
typedef struct {
    double x;
    double y;
} Point;

// Rectangle structure with nested Point structures
typedef struct {
    Point upperLeft;
    Point lowerRight;
} Rectangle;

// Function prototypes
double computeArea(Rectangle r);
Point computeCenter(Rectangle r);
void moveRectangle(Rectangle *r, double x, double y);
double calculateDistance(Point p1, Point p2);
void displayRectangle(Rectangle r);

int main() {
    Rectangle rect;
    Point center, newCenter;
    double area, moveX, moveY, distance;
    
    // Initialize rectangle
    printf("Enter upper left coordinates (x y): ");
    scanf("%lf %lf", &rect.upperLeft.x, &rect.upperLeft.y);
    printf("Enter lower right coordinates (x y): ");
    scanf("%lf %lf", &rect.lowerRight.x, &rect.lowerRight.y);
    
    // Display initial rectangle
    printf("Initial Rectangle:\n");
    displayRectangle(rect);
    
    // Compute and display area
    area = computeArea(rect);
    printf("Area: %.2f square units\n", area);
    
    // Compute and display center
    center = computeCenter(rect);
    printf("Center: (%.2f, %.2f)\n", center.x, center.y);
    
    // Move rectangle
    printf("\nEnter movement values (x y): ");
    scanf("%lf %lf", &moveX, &moveY);
    
    moveRectangle(&rect, moveX, moveY);
    
    // Display moved rectangle
    printf("Moved Rectangle:\n");
    displayRectangle(rect);
    
    // Calculate new center and distance moved
    newCenter = computeCenter(rect);
    distance = calculateDistance(center, newCenter);
    printf("New Center: (%.2f, %.2f)\n", newCenter.x, newCenter.y);
    printf("Distance moved: %.2f units\n", distance);
    
    return 0;
}

double computeArea(Rectangle r) {
    double width = r.lowerRight.x - r.upperLeft.x;
    double height = r.upperLeft.y - r.lowerRight.y;
    return width * height;
}

Point computeCenter(Rectangle r) {
    Point center;
    center.x = (r.upperLeft.x + r.lowerRight.x) / 2.0;
    center.y = (r.upperLeft.y + r.lowerRight.y) / 2.0;
    return center;
}

void moveRectangle(Rectangle *r, double x, double y) {
    r->upperLeft.x += x;
    r->upperLeft.y += y;
    r->lowerRight.x += x;
    r->lowerRight.y += y;
}

double calculateDistance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

void displayRectangle(Rectangle r) {
    printf("Upper Left: (%.2f, %.2f)\n", r.upperLeft.x, r.upperLeft.y);
    printf("Lower Right: (%.2f, %.2f)\n", r.lowerRight.x, r.lowerRight.y);
}