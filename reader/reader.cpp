#include "reader.h"
#include <iostream>
#include <fstream>
#include <cstdio>
#include <cstdlib>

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

// Считывает часть вектора из файла 
double* read_vector_batch(int size, int rank, int proccess_count){
    // size = количество чисел в строке (формально весь вектор size)
    // rank = номер процесса (0, 1, 2 ... proccess_count - 1)
    // proccess_count = количество процессов
    // folder_path = путь к папке, где лежат матрицы/вектора (в идеале /data)
    
    printf("[%d] Start read vector\n", rank);

    int len = size / proccess_count; // кол-во строк

    double* vector = static_cast<double *>(malloc(len * sizeof(double)));

    if (!vector) {
        printf("Error with vector creation\n");
        return NULL;
    }

    // filepath = "/data/1024_2/vector/0.dat" 
    // filepath = "/data/1024_2/vector/1.dat" 
    // Достаточно передать только /data или папку, где лежит папка 1024_2
    // Остальное соберём из того, что есть
    // filepath = folder_path + "/{size}_{proccess_count}/vector/{rank}.dat"

    char filepath[256];
    sprintf(filepath, "%d_%d/vector/%d.dat", size, proccess_count, rank);
    printf("Filepath: %s\n", filepath);

    ifstream vector_file(filepath);

    if (!vector_file.is_open()) {
        cerr << "Error while openning file " << filepath << endl;
        return NULL;
    }

    for(int i = 0; i < len; ++i){
        vector_file >> vector[i];
    }

    vector_file.close();

    printf("[%d] End read vector\n", rank);

    return vector;
}

// Выделяет память для части матрицы
double** create_matrix_batch(int N, int M){
    // N - количество строк
    // M - количество столбцов

    double** matrix = static_cast<double **>(malloc(N * sizeof(double *)));
    
    for (int i = 0; i < N; ++i)
    {
        matrix[i] = static_cast<double *>(malloc(M * sizeof(double)));
    }

    return matrix;
}

// Считывает часть матрицы из файла 
double** read_matrix_batch(int size, int rank, int proccess_count){
    // size = количество чисел в строке (формально вся матрица size x size)
    // rank = номер процесса (0, 1, 2 ... proccess_count - 1)
    // proccess_count = количество процессов
    // folder_path = путь к папке, где лежат матрицы/вектора (в идеале /data)
    printf("[%d] Start read matrix\n", rank);

    int len = size / proccess_count; // кол-во строк

    double** matrix = create_matrix_batch(len, size);

    if (!matrix) {
        printf("Error with matrix creation\n");
        return NULL;
    }
    // filepath = "/data/1024_2/matrix/0" 
    // filepath = "/data/1024_2/matrix/1" 
    // Достаточно передать только /data или папку, где лежит папка 1024_2
    // Остальное соберём из того, что есть
    // filepath = "{size}_{proccess_count}/matrix/{rank}.dat"

    char filepath[256];
    sprintf(filepath, "%d_%d/matrix/%d.dat", size, proccess_count, rank);
    printf("Filepath: %s\n", filepath);

    ifstream matrix_file(filepath);

    if (!matrix_file.is_open()) {
        cerr << "Error while openning file " << filepath << endl;
        return NULL;
    }

    for(int i = 0; i < len; ++i){
        for(int j = 0; j < size; ++j){
            matrix_file >> matrix[i][j];
        }
    }

    matrix_file.close();

    printf("[%d] End read matrix\n", rank);

    return matrix;
}