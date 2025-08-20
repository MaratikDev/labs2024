#include <stdio.h>
#include <math.h>
#define EPS 0.000001
#define INPUT_COUNT 2
enum LengthInput {
    CORRECT_INPUT,
    INCORRECT_INPUT
};
enum PointCoordinates {
    ONLINES12,
    ONLINES13,
    ONLINES23,
    ONLINE1,
    ONLINE2,
    ONLINE3,
    REGION1,
    REGION2,
    REGION3,
    REGION4,
    REGION5,
    REGION6,
    REGION7,
};
enum ProgramStatus{
    SUCSESS,
    ERROR
};
int isLarger(float x, float y);
int isEqual(float x, float y);
float fun1(float x);
float fun2(float x);
float fun3(float x);
enum LengthInput inputPointCoordinates(float* x, float* y);
enum PointCoordinates getPointCoordinates(float x, float y, float line1, float line2, float line3);
void printPointLocation(float x,float y, float line1,float line2,float line3);
int main()
{
    float x;
    float y;
    float line1;
    float line2;
    float line3;
    enum ProgramStatus status=SUCSESS;
    if (inputPointCoordinates(&x, &y)) {
        status=ERROR;
    }
    if (status==SUCSESS){
        line1 = fun1(x);
        line2 = fun2(x);
        line3 = fun3(x);
        printPointLocation(x,y,line1,line2,line3);
    }
    return status;
}
int isLarger(float x, float y) {
    return (x - y) > EPS;
}
int isEqual(float x, float y) {
    return fabs(x - y) <= EPS;
}
float fun1(float x) {
    return 2 * x + 2;
}
float fun2(float x) {
    return 0.5 * x - 1;
}
float fun3(float x) {
    return -1 * x + 2;
}
void printPointLocation (float x,float y,float line1,float line2,float line3){
    switch (getPointCoordinates(x, y, line1, line2, line3)) {
    case ONLINES12:
        printf("Point placed on lines 1 and 2");
        break;
    case ONLINES13:
        printf("Point placed on lines 1 and 3");
        break;
    case ONLINES23:
        printf("Point placed on lines 2 and 3");
        break;
    case ONLINE1:
        printf("Point placed on line 1");
        break;
    case ONLINE2:
        printf("Point placed on line 2");
        break;
    case ONLINE3:
        printf("Point placed on line 3");
        break;
    case REGION1:
        printf("Point placed in region 1");
        break;
    case REGION2:
        printf("Point placed in region 2");
        break;
    case REGION3:
        printf("Point placed in region 3");
        break;
    case REGION4:
        printf("Point placed in region 4");
        break;
    case REGION5:
        printf("Point placed in region 5");
        break;
    case REGION6:
        printf("Point placed in region 6");
        break;
    case REGION7:
        printf("Point placed in region 7");
        break;
    }
}
enum LengthInput inputPointCoordinates(float* x, float* y) {
    if (scanf("%f%f", x, y) == INPUT_COUNT) {
        return CORRECT_INPUT;
    }
    else {
        return INCORRECT_INPUT;
    }
}
enum PointCoordinates getPointCoordinates(float x, float y, float line1, float line2, float line3) {
    int line1EqualY=isEqual(line1,y);
    int line2EqualY=isEqual(line2, y);
    int line3EqualY=isEqual(line3, y);
    int line1LargerY=isLarger(line1,y);
    int line1SmallerY=isLarger(y,line1);
    int line2LargerY=isLarger(line2,y);
    int line2SmallerY=isLarger(y,line2);
    int line3LargerY=isLarger(line3,y);
    int line3SmallerY=isLarger(y,line3);
    enum PointCoordinates pointCoordinates;

    if ((line1EqualY) && (line2EqualY)) {
        pointCoordinates = ONLINES12;
    }
    else if ((line1EqualY) && (line3EqualY)) {
        pointCoordinates = ONLINES13;
    }
    else if ((line2EqualY) && (line3EqualY)) {
        pointCoordinates = ONLINES23;
    }
    else if (line1EqualY) {
        pointCoordinates = ONLINE1;
    }
    else if (line2EqualY) {
        pointCoordinates = ONLINE2;
    }
    else if (line3EqualY) {
        pointCoordinates = ONLINE3;
    }
    else if ((line1LargerY) && (line2SmallerY) && (line3SmallerY)) {
        pointCoordinates = REGION1;
    }
    else if ((line1LargerY) && (line2LargerY) && (line3SmallerY)) {
        pointCoordinates = REGION2;
    }
    else if ((line1LargerY) && (line2LargerY) && (line3LargerY)) {
        pointCoordinates = REGION3;
    }
    else if ((line1SmallerY) && (line2LargerY) && (line3LargerY)) {
        pointCoordinates = REGION4;
    }
    else if ((line1SmallerY) && (line2SmallerY) && (line3LargerY)) {
        pointCoordinates = REGION5;
    }
    else if ((line1SmallerY) && (line2SmallerY) && (line3SmallerY)) {
        pointCoordinates = REGION6;
    }
    else {
        pointCoordinates = REGION7;
    }
    return pointCoordinates;
}

