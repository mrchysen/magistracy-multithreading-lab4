#ifndef READER_H
#define READER_H

#include <stdexcept>

// Объявления функций для чтения данных из файлов
// Испольуется для однопоточной программы и OMP
void read_vector_to(double* vec, int size);
void read_matrix_to(double** mat, int size);

// Функции для батчевого чтения матриц
//void read_batch_vector_to(double* vec, int size);
//void read_batch_matrix_to(double** mat, int size);

void print_vec(double* vec, int size);
void print_matrix(double** mat, int size);

#endif