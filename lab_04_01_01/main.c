#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define LENGTHINPUT 1
#define EPS 0.000001

enum LengthInput {
    CORRECT,
    INCORRECT
};

enum ProgramStatus {
    SUCCESS,
    ERROR
};

enum LengthInput inputArrayLen(int* n);
int findLastZero(double* arr, int n);
int findFirstMax(double* arr, int n);
double findAverageFirstZero(int start, int end, double* arr);
double findAverageFirstMax(int start, int end, double* arr);
int mini(int a, int b);
int maxi(int a, int b);
enum ProgramStatus findAns(double* arr, int n);
double* createArr(int n);
double* inputArr(int n);
int isLarger(double x, double y);
int isEqual(double x, double y);
void freeArr(double* arr);


int main() {
    int n;
    double* arr = NULL;
    enum ProgramStatus status = SUCCESS;

    if(inputArrayLen(&n)) {
        status=ERROR;
    }

    if (status==SUCCESS) {
        if ((arr = inputArr(n)) == NULL) {
            status = ERROR;
        }
        if(status == SUCCESS){
            status = findAns(arr, n);
        }
    }
    return status;
}

enum ProgramStatus findAns(double* arr, int n) {
    enum ProgramStatus status = SUCCESS;
    int lastZero = findLastZero(arr, n);
    int firstMax = findFirstMax(arr, n);
    if((lastZero == -1) || (lastZero == firstMax)) {
        printf("%d", 0);
    }
    else {
        if (lastZero<firstMax) {
            double ans = findAverageFirstZero(lastZero, firstMax, arr);
            printf("%lf", ans);
        }
        else if(lastZero > firstMax) {
            double ans = findAverageFirstMax(firstMax, lastZero, arr);
            printf("%lf", ans);
        }

    }
    freeArr(arr);
    return status;
}

int findLastZero(double* arr, int n) {
    int ans =- 1;
    for (int i = 0; i < n; i++)
    {
        if (isEqual(arr[i], 0)) {
            ans = i;
        }
    }
    return ans;
}

int findFirstMax(double* arr, int n) {
    double* ans=arr;
    for (int i = 0; i < n; i++)
    {
        if (isLarger(arr[i], *ans)) {
            ans = arr + i;
        }
    }
    return ans - arr;
}

double findAverageFirstZero(int start, int end, double* arr) {
    double sum = 0;
    double len = end - start;
    for(int i = start + 1; i <= end; i++) {
        sum += arr[i];
    }
    return sum / len;
}

double findAverageFirstMax(int start, int end, double* arr) {
    double sum = 0;
    double len = end - start ;
    for(int i = start; i < end; i++) {
        sum += arr[i];
    }
    return sum / len;
}


enum LengthInput inputArrayLen(int* n) {
    enum LengthInput status = CORRECT;
    if ((scanf("%d", n) == LENGTHINPUT) && (*n > 0)) {
        status = CORRECT;
    }
    else {
        status = INCORRECT;
    }
    return status;
}

int mini(int a, int b) {
    if(a < b) {
        return a;
    }
    return b;
}

int maxi(int a,int b) {
    if(a > b) {
        return a;
    }
    return b;
}

double* createArr(int n) {
    double* arr = (double*)malloc(n * sizeof(double));
    return arr;
}

double* inputArr(int n) {
    double* arr = createArr(n);
    double* status = arr;
    if (status != NULL) {
        for (int i = 0; i < n; i++) {
            if (scanf("%lf", arr+i) != LENGTHINPUT) {
                status = NULL;
                freeArr(arr);
                break;
            }
        }
    }
    return status;
}

int isLarger(double x, double y) {
    return (x - y) > EPS;
}

int isEqual(double x, double y) {
    return fabs(x - y) <= EPS;
}

void freeArr(double* arr) {
    free(arr);
    arr = NULL;
}


