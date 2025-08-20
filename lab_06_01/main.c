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
enum LengthInput inputMatLen(int* matLen);
int** inputMat(int** mat, int matLen);
void swapElements(int* firstElem, int* secondElem);
void printMat(int** mat, int matLen);
void transporation(int** mat, int matLen);
int** createMat(int matLen);
void freeMat(int** mat);
void transform(int** mat, int* vec, int matLen);

int main() {
    int matLen;
    int** mat = NULL;
    enum ProgramStatus status = SUCCESS;
    if(inputMatLen(&matLen)) {
        status = ERROR;
    }
    if ((status == SUCCESS) && (matLen > 0)) {
        mat = createMat(matLen);
        if (mat != NULL){
            if (inputMat(mat, matLen) == NULL) {
                status = ERROR;
            }
            if(status == SUCCESS) {
                transporation(mat, matLen);
                printMat(mat, matLen);
                freeMat(mat);
            }
        }
        else{
            status = ERROR;
        }
    }

    return status;
}
enum LengthInput inputMatLen(int* matLen) {
    enum LengthInput status;
    if ((scanf("%d", matLen) == LENGTHINPUT) && (*matLen >= 0)) {
        status = CORRECT;
    }
    else {
        status = INCORRECT;
    }
    return status;
}
int** inputMat(int** mat, int matLen) {

        for (int i = 0; i < matLen; i++) {
            for(int j =0; j<matLen; j++) {
                if (scanf("%d", mat[i]+j) != LENGTHINPUT) {
                    freeMat(mat);
                    mat = NULL;
                    break;
                }
            }
            if (mat ==NULL) {
                break;
            }

        }

    return mat;
}

void swapElements(int* firstElem, int* secondElem) {
    int term = *firstElem;
    *firstElem = *secondElem;
    *secondElem = term;
}

void printMat(int** mat, int matLen) {
    for(int i = 0; i<matLen; i++) {
        printf("\n");
        for (int j =0; j<matLen; j++) {
            printf("%d ", mat[i][j]);
        }
    }
}

void transporation(int** mat,int matLen) {
    for (int i = 0; i < matLen-1; i++) {
        for(int j = 0; j < matLen-i-1; j++) {
            swapElements(mat[i]+j, mat[matLen-j-1]+(matLen-i-1));
        }
    }
}


void transform(int** mat, int* vec, int matLen) {
    for(int i = 0; i < matLen; i++) {
        mat[i] = vec + i * matLen;
    }
}

int** createMat(int matLen) {
    int** mat = (int**)calloc(matLen, sizeof(int*));
    int* vec = (int*)calloc(matLen * matLen, sizeof(int));
    transform(mat, vec, matLen);
    return mat;
}

void freeMat(int** mat) {
    free(*mat);
    free(mat);
}
