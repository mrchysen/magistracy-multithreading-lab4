#include "reader.h"
#include <iostream>
#include <fstream>

using namespace std;

void read_vector_to(double* vec, int size) {
    printf("Start to read matrix with size: %d\n", size);

    char filename[64];
    sprintf(filename, "./%d_1/v.dat", size);
    ifstream f(filename);

    if (!f.is_open())
    {
        printf("Vector file not found: %s\n", filename);
        throw runtime_error("No vector file");
    }

    for (int i = 0; i < size; ++i)
    {
        f >> vec[i];
    }

    f.close();
}

void read_matrix_to(double** mat, int size) {
    printf("Start to read matrix with size: %dx%d\n", size, size);

    char filename[64];
    sprintf(filename, "./%d_1/m.dat", size);
    ifstream f(filename);

    if (!f.is_open())
    {
        printf("Matrix file not found: %s\n", filename);
        throw runtime_error("No matrix file");
    }
    
    for (int i = 0; i < size; ++i)
    {
        for (int j = 0; j < size; ++j)
        {
            f >> mat[i][j];
        }
    }

    f.close();

    printf("Matrix was read\n");
}

void print_vec(double* vec, int size){
    printf("--- Print vector ---\n");
    for(int i = 0; i < size; i++){
        printf("%f ", vec[i]);
    }
    printf("\n");
    printf("---\n");
}

void print_matrix(double** mat, int size){
    printf("--- Print matrix ---\n");
    for (int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            printf("%f ", mat[i][j]);
        }
        printf("\n");
    }
    printf("---\n");
}