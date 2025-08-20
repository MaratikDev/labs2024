#include <stdio.h>
#include <math.h>
#define INPUT_COUNT_NUMS 2
#define INPUT_COUNT_EPS 1

enum CorrectInput {
    CORRECT,
    INCORRECT
};

enum ProgramStatus {
    SUCCESS,
    ERROR
};

double integral(double left, double right, double eps);
double fun(double x);
int notEqual(double x, double y, double eps);
double sumrectangle(double left, double right, int n, double eps);
enum CorrectInput inputX(double* left, double* right);
enum CorrectInput inputEps(double* eps);
int isLarger(double x, double y, double eps);


int main() {
    enum ProgramStatus status = SUCCESS;
    double eps;
    double left;
    double right;

    if ((inputX(&left, &right)) || (inputEps(&eps))) {
        status = ERROR;
    }
    if (status == SUCCESS) {
        printf("%.6f", integral(left, right, eps));
    }
    return status;
}

enum CorrectInput inputX(double* left, double* right) {
    enum CorrectInput status;
    if ((scanf("%lf%lf", left, right) == INPUT_COUNT_NUMS) && (*left > 0) && (*right > 0)) {
        status = CORRECT;
    }
    else {
        status = INCORRECT;
    }
    return status;
}

enum CorrectInput inputEps(double* eps) {
    if ((scanf("%lf", eps) == INPUT_COUNT_EPS) && (*eps > 0)) {
        return CORRECT;
    }
    else {
        return INCORRECT;
    }
}



double integral(double left, double right, double eps) {
    double ans = 0;
    int n = 1;
    double nextans = sumrectangle(left, right, n, eps);

    while (notEqual(ans, nextans, eps)) {
        nextans = sumrectangle(left, right, n * 2, eps);
        ans = sumrectangle(left, right, n, eps);
        n = n * 2;
    }
    return nextans;
}


double fun(double x) {
    return log(x);
}

double sumrectangle(double left, double right, int n, double eps) {
    double sum = 0;
    double iterationStep = (right - left) / (n + 1);
    double iterationCoordinate = 0;
    for (int i = 0; i < n; i++) {
        iterationCoordinate = left + (i + 1) * iterationStep;
        sum += fun(iterationCoordinate) * iterationStep;

    }
    return sum;

}
int notEqual(double x, double y, double eps) {
    return  fabs(x - y) > eps;
}
int isLarger(double x, double y, double eps) {
    return (x - y) > eps;
}


