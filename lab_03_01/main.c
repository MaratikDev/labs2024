#include <stdio.h>
#include <math.h>
#define INPUT_COUNT 1

enum LengthInput {
    CORRECT,
    INCORRECT
};

enum ProgramStatus {
    SUCCESS,
    ERROR
};

int notEqual(float x, float y, float eps);
int factorial(int n);
enum LengthInput inputEps(float* eps);
float sumSeq(float eps);
float fun(int n);

int main()
{
    enum ProgramStatus status = SUCCESS;
    float eps;
    if (inputEps(&eps)) {
        status = ERROR;
    }
    if (status == SUCCESS) {


        printf("%.6f", sumSeq(eps));
    }

    return status;
}

float sumSeq(float eps) {
    float sum = 0;
    int i = 0;
    float sumnext = fun(i);
    while (notEqual(sumnext, sum, eps)) {
        sum += fun(i);
        sumnext += fun(i+1);
        i ++;
    }
    return sumnext;
}


int factorial(int n) {
    if (n == 0) {
        return 1;
    }
    return n * factorial(n - 1);
}
float fun(int i) {
    return pow((-1), i) / factorial(i);
}
enum LengthInput inputEps(float* eps) {
    enum LengthInput status;
    if ((scanf("%f", eps) == INPUT_COUNT) && (*eps > 0)) {
        status = CORRECT;
    }
    else {
        status = INCORRECT;
    }
    return status;
}
int notEqual(float x, float y, float eps) {
    return  fabs(x - y) > eps;
}


