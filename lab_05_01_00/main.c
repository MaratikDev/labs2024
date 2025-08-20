#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define LENGTHINPUT 1

enum LengthInput {
    CORRECT,
    INCORRECT
};

enum ProgramStatus {
    SUCCESS,
    ERROR
};

enum LengthInput inputArrayLen(int* arrLen);
int* createArr(int arrLen);
void freeArr(int* arr);
int* inputArr(int* arr,int arrLen);
void swapElements(int* firstElem, int* seсondElem);
void sortArr(int* arr, int arrLen);
void printArr(int* arr, int arrLen);

int main() {
    int arrLen;
    int* arr = NULL;
    enum ProgramStatus status = SUCCESS;
    if (inputArrayLen(&arrLen)) {
        status = ERROR;
    }
    if (status == SUCCESS) {
        arr = createArr(arrLen);
        if (arr != NULL) {
            if (inputArr(arr, arrLen) == NULL) {
                status = ERROR;
            }
            if(status == SUCCESS) {
                sortArr(arr, arrLen);
                printArr(arr, arrLen);
                freeArr(arr);
            }
        }
        else {
            status = ERROR;
        }
    }
    return status;
}

enum LengthInput inputArrayLen(int* arrLen) {
    enum LengthInput status;
    if ((scanf("%d", arrLen) == LENGTHINPUT) && (*arrLen >= 0))  {
        status = CORRECT;
    }
    else {
        status = INCORRECT;
    }
    return status;
}

int* inputArr(int* arr, int arrLen) {
    for (int i = 0; i < arrLen; i++) {
        if (scanf("%d", arr+i) != LENGTHINPUT) {
            freeArr(arr);
            arr = NULL;
            break;
        }
    }
    return arr;
}


void swapElements(int* firstElem, int* secondElem) {
    int temp = *firstElem;
    *firstElem = *secondElem;
    *secondElem = temp;
}

void sortArr(int* arr, int arrLen) {
    for(int i = 0; i < arrLen - 1; i++) {
        for(int j = i + 1; j < arrLen; j++) {
            if (arr[i] > 0) {
                if((arr[i] > arr[j]) && (arr[j] > 0)) {
                    swapElements( arr + i, arr + j);
                }
            }
            else if(arr[i] < 0) {
                if((arr[j] > arr[i]) && (arr[j] != 0)) {
                    swapElements(arr + i, arr + j);
                }
            }
            else {
                swapElements(arr + i, arr + j);
            }
        }
    }
}
void printArr(int* arr, int arrLen) {
    for(int i = 0; i < arrLen; i++) {
        printf("%d ",arr[i]);
    }
}
int* createArr(int arrLen) {
    return (int*)malloc(arrLen * sizeof(int));
}
void freeArr(int* arr) {
    free(arr);
}
