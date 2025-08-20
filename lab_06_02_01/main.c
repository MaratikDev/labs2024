#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define LENGTHINPUT 1
#define LENGTHINPUTMATRIX 2

enum LengthInput {
    CORRECT,
    INCORRECT
};

enum ProgramStatus {
    SUCCESS,
    ERROR
};
enum LengthInput inputMatLen(int* rows, int* columns);
int** inputMat(int** mat, int rows, int columns);
void printMat(int** mat, int rows, int columns);
int* findMax(int** mat, int rows, int columns);
int getSum(int** mat, int rows, int columns);
void changeMax(int** mat, int rows, int columns);
void freeMat(int** mat);
int** createMat(int rows, int columns);
void transform(int** mat, int* vec, int rows, int columns);

int main() {
    int rows, columns;
    int** mat = NULL;
    enum ProgramStatus status = SUCCESS;
    if(inputMatLen(&rows, &columns)) {
        status=ERROR;
    }
    if ((status == SUCCESS) && (rows > 0) && (columns > 0)) {
        mat = createMat(rows,columns);
        if(mat != NULL) {
            if ((inputMat(mat, rows, columns)) == NULL) {
                status = ERROR;
            }
            if(status == SUCCESS) {
                changeMax(mat, rows, columns);
                printMat(mat, rows, columns);
                freeMat(mat);
            }
        }
        else {
            status = ERROR;
        }
    }

    return status;
}
enum LengthInput inputMatLen(int* rows,int* columns) {
    enum LengthInput status;
    if ((scanf("%d %d", rows, columns) == LENGTHINPUTMATRIX) && (*rows >= 0) && (*columns >= 0))  {
        status = CORRECT;
    }
    else {
        status = INCORRECT;
    }
    return status;
}
int** inputMat(int** mat, int rows, int columns) {
    if (mat) {
        for (int i = 0; i < rows; i++) {
            for(int j = 0; j < columns; j++) {
                if (scanf("%d", mat[i]+j) != LENGTHINPUT) {
                    freeMat(mat);
                    mat = NULL;
                    break;
                }
            }
            if(mat==NULL) {
                break;
            }

        }
    }
    return mat;
}
void printMat(int** mat, int rows, int columns) {
    for(int i = 0; i < rows; i++){
        printf("\n");
        for (int j = 0; j < columns; j++){
            printf("%d ", mat[i][j]);
        }
    }
}
void changeMax(int** mat, int rows, int columns) {
    *findMax(mat, rows, columns) = getSum(mat, rows, columns);
}
int* findMax(int** mat, int rows, int columns) {
    int* maxElem = mat[0];
    for(int i = 0; i < rows; i++){
        for (int j = 0; j < columns; j++) {
            if(mat[i][j] > *maxElem){
                maxElem=mat[i]+j;
            }
        }
    }
    return maxElem;
}
int getSum(int** mat, int rows, int columns) {
    int sum = 0;
    for (int i=0; i < rows - 1; i++){
        for(int j=0; j < rows-i-1; j++){
            sum += mat[i][j];
        }
    }
    return sum;
}
void transform(int** mat, int* vec, int rows,int columns) {
    for(int i = 0; i < rows; i++) {
        mat[i] = vec + i * columns;
    }
}
int** createMat(int rows, int columns) {
    int** mat = (int**)calloc(rows, sizeof(int*));
    int* vec = (int*)calloc(rows * columns, sizeof(int));
    transform(mat, vec, rows, columns);
    return mat;
}
void freeMat(int** mat) {
    free(*mat);
    free(mat);
}
