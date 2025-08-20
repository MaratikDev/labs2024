#include <stdio.h>
#include <math.h>
#define INPUT_COUNT 3
#define MINAMOUNT 2
#define EPS 0.000001

enum CorrectInput{
    CORRECT,
    INCORRECT
};

enum ProgramStatus{
    SUCCESS,
    ERROR
};

int isLargerOrEqual(float x, float y);
float fun(float x);
enum CorrectInput inputX(float* left, float* right, int* amount);
void defForX(float left, float right, float step);
void defForFX(float left, float right, float step);
void defwhileX(float left, float right, float step);
void defwhileFX(float left, float right, float step);
void defdowhileX(float left, float right, float step);
void defdowhileFX(float left, float right, float step);
void printX(float i);
void printY(float i);
float getStep(float left, float right, int  amount);


int main()
{
    float left;
    float right;
    int amount;
    float step;
    enum ProgramStatus status = SUCCESS;
    if(inputX(&left, &right, &amount)) {
        status=ERROR;
    }
    if (status==SUCCESS){
        step=getStep(left, right, amount);
        defForX(left, right, step);
        defForFX(left, right, step);
        defwhileX(left, right, step);
        defwhileFX(left, right, step);
        defdowhileX(left, right, step);
        defdowhileFX(left, right, step);
    }
    return status;
}

float fun(float x){
    float y = (sin(x) * sin(x)) / x;
    if ( isnan (y) || isinf (y) ){
        return NAN;
    }
    return y;
}

enum CorrectInput inputX(float* left, float* right, int* amount) {
    enum CorrectInput status;
    if (  (scanf("%f%f%i", left, right, amount) == INPUT_COUNT) && (*left < *right) && (*amount >= MINAMOUNT)  ) {
        status = CORRECT;
    }
    else {
        status = INCORRECT;
    }
    return status;
}

void defForX(float left, float right, float step){
    printf("\nfor:\n");
    printf("x    | ");
    for(float i = left; isLargerOrEqual(right, i); i += step){
        printX(i);
    }
}

void defForFX(float left, float right, float step){
    printf("\nf(x) | ");
    for(float i = left;isLargerOrEqual(right, i);i += step){
        printY(i);
    }
    printf("\n");
}

void defwhileX(float left, float right, float step){
    printf("\nwhile:\n");
    printf("x    | ");
    float i = left;
    while(i <= right){
        printX(i);
        i += step;
    }
}

void defwhileFX(float left, float right, float step){
    float i = left;
    printf("\nf(x) | ");
    while(isLargerOrEqual(right, i)){


        printY(i);
        i += step;

    }
    printf("\n");
}

void defdowhileX(float left, float right, float step){
    printf("\ndo while:\n");
    printf("x    | ");
    float i = left;
    do{
        printX(i);
        i += step;
    }while(isLargerOrEqual(right, i));
}

void defdowhileFX(float left, float right, float step){
    printf("\nf(x) | ");
    float i = left;
    do{

        printY(i);
        i += step;

    }while(isLargerOrEqual(right, i));
}

int isLargerOrEqual(float x, float y) {
    return ((x - y) > EPS) || (fabs(x - y) < EPS);
}

void printX(float i){
    printf("%.3f", i);
    printf(" | ");
}

void printY(float i){
    if (isnan(i)){
        printf(" ");
        printf("%.3f", fun(i));
        printf("  | ");
    }
    else{
        printf("%.3f", fun(i));
        printf(" | ");
    }
}
float getStep(float left, float right, int  amount){
    return (right - left)/(amount - 1);
}
