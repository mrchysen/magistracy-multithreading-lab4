#include "./reader/reader.h"
#include "./timer/timer.h"
#include "./foldercreater/foldercreater.h"
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <cmath>
#include <omp.h>

#ifndef MATHSIZE
#define MATHSIZE 1024
#endif

using namespace std;

double mult_vec_row(double* vec, double* mat_row, int i);
void save_results(double elapsed, int iterations, int threads, double* x, int debug_flag);

int main(int argc, char* argv[]){
    int debug = atoi(argv[1]);
    int threads = atoi(argv[2]);

    omp_set_dynamic(0);
    omp_set_num_threads(threads);

    static double* A[MATHSIZE];       // Матрица 
    for(int i = 0; i < MATHSIZE; i++) {
        A[i] = new double[MATHSIZE];
    }

    static double b[MATHSIZE];        // Правая часть
    static double x[MATHSIZE];        // Решение на шаге n
    static double x_n[MATHSIZE];      // Решение на шаге n+1

    for(int i = 0; i < MATHSIZE ; i++){
        x[i] = 0;
    }

    read_vector_to(b, MATHSIZE);
    read_matrix_to(A, MATHSIZE);

    if(debug){
        print_matrix(A, MATHSIZE);
        print_vec(b, MATHSIZE);
    }

    int it = 0; // Количество итерация
    double dif; // Разность между |xn - xn+1|

    Timer timer;
    timer.start();

    do{
        #pragma omp parallel for schedule(static)
        for(int i = 0; i < MATHSIZE; i++){
            x_n[i] = 1.0/A[i][i] * (b[i] - mult_vec_row(x, A[i], i));
        }

        dif = 0.0;
        for (int i = 0; i < MATHSIZE; ++i)
        {
            double curent_dif = fabs(x_n[i] - x[i]);
            if (curent_dif > dif) dif = curent_dif;

            x[i] = x_n[i];
        }
    } while(dif > 1e-8 && it++ < 10000);

    save_results(timer.elapsed(), it, threads, x, debug);
    
    return 0;
}

double mult_vec_row(double* vec, double* mat_row, int i){
    double sum = 0;

    for (int j = 0; j < MATHSIZE; j++){
        if(i == j) continue;
        
        sum += vec[j] * mat_row[j];
    }

    return sum;
}

void save_results(double elapsed, int iterations, int threads, double* x, int debug_flag){
    printf("iterations: %d\n", iterations);
    printf("time: %10.8f\n", elapsed);
    if(debug_flag){
        printf("--- answer ---\n");
        print_vec(x, MATHSIZE);
    }

    create_folder("out");

    FILE* time;
    char file_time[40];

    sprintf(file_time, "./out/time_%d.csv", MATHSIZE);
    if ((time = fopen(file_time, "a")) == NULL) {
        printf("Error at opening of the file.\n");
        exit(1);
    }
    fprintf(time, "%d,%.12le,%d\n", threads, elapsed, iterations);
    fclose(time);
}