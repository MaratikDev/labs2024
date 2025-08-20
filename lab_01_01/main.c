#include <stdio.h>
#define EPS 0.000001
#define INPUT_COUNT 2
enum PointLocation {
    UNDER_LINE,
    ON_LINE ,
    ABOVE_LINE
};
enum LengthInput {
    CORRECT_INPUT,
    INCORRECT_INPUT
};
enum ProgramStatus{
    SUCSESS,
    ERROR
};
float fun(float x);
enum LengthInput inputPointCoordinates(float* x, float* y);
int isLarger(float x, float y);
enum PointLocation getPointCoordinates(float x, float y, float lineY);
void printPointLocation(float x,float y,float lineY);
int main()
{
    float x;
    float y;
    float lineY;
    enum ProgramStatus status;
    status=SUCSESS;
    if (inputPointCoordinates(&x, &y)) {
        status=ERROR;
    }
    if (status==SUCSESS){
        lineY = fun(x);
        printPointLocation(x,y,lineY);
    }
    return status;
}
float fun(float x) {
    return x * 0.5 + 1;
}
enum LengthInput inputPointCoordinates(float* x, float* y) {
    if (scanf("%f%f", x, y) == INPUT_COUNT) {
        return CORRECT_INPUT;
    }
    else {
        return INCORRECT_INPUT;
    }
}
int isLarger(float x, float y) {
    return (x - y) > EPS;
}
enum PointLocation getPointCoordinates(float x, float y, float lineY) {
    enum PointLocation pointLocation;
    if (isLarger(y, lineY)) {
        pointLocation=ABOVE_LINE;
    }
    else if (isLarger(lineY, y)) {
        pointLocation=UNDER_LINE;
    }
    else {
        pointLocation=ON_LINE;
    }

    return pointLocation;

}
void printPointLocation(float x,float y,float lineY){
    switch (getPointCoordinates(x, y, lineY)) {
    case UNDER_LINE:
        printf("Point is under the line");
        break;
    case ABOVE_LINE:
        printf("Point is above the line");
        break;
    case ON_LINE:
        printf("Point is on the line");
        break;
    }
}


