#ifndef READER_H
#define READER_H

#include <stdexcept>

// Объявления функций для чтения данных из файлов
// Испольуется для однопоточной программы и OMP
void read_vector_to(double* vec, int size);
void read_matrix_to(double** mat, int size);

// Функции для батчевого чтения матриц
double* read_vector_batch(int size, int rank, int proccess_count);
double** read_matrix_batch(int size, int rank, int proccess_count);

void print_vec(double* vec, int size);
void print_matrix(double** mat, int size);

#endif