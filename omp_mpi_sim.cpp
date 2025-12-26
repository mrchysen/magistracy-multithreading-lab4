#include "./reader/reader.h"
#include "./timer/timer.h"
#include "./foldercreater/foldercreater.h"
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <cmath>
#include <ctime>

#include <mpi.h>
#include <omp.h>

#ifndef MATHSIZE
#define MATHSIZE 1024
#endif

using namespace std;

double mult_vec_row(double* vec, double* mat_row, int i);
void save_results(double elapsed, int iterations, int threads, int proccesses, double* x, int debug_flag);

int main(int argc, char* argv[]){
    int debug = atoi(argv[1]);
    int threads = atoi(argv[2]);

    omp_set_dynamic(0);
    omp_set_num_threads(threads);

    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int local_size = MATHSIZE / size;   

    double** A_local;       // Матрица
    double* b_local;        // Правая часть
    double* x = new double[MATHSIZE];   // Решение на шаге n
    double* x_local = new double[local_size];
    double* x_n_local = new double[local_size];

    A_local = read_matrix_batch(MATHSIZE, rank, size);
    b_local = read_vector_batch(MATHSIZE, rank, size);

    for(int i = 0; i < local_size ; i++){
        x_local[i] = 0;
        x_n_local[i] = 0;
    }
    for(int i = 0; i < MATHSIZE ; i++){
        x[i] = 0;
    }

    if(debug){
        print_matrix(A_local, local_size);
        print_vec(b_local, local_size);
    }

    int it = 0; // Количество итерация
    double dif_local; // Разность между |xn - xn+1|
    double max_dif;

    MPI_Barrier(MPI_COMM_WORLD);
    Timer timer;
    timer.start();

    do{
        #pragma omp parallel for schedule(static)
        for(int i = 0; i < local_size; i++){
            int global_i = rank * local_size + i;
            
            x_n_local[i] = 1.0/A_local[i][global_i] * 
                (b_local[i] - mult_vec_row(x, A_local[i], global_i));
        }

        dif_local = 0.0;
        for (int i = 0; i < local_size; ++i)
        {
            double curent_dif = fabs(x_n_local[i] - x_local[i]);
            if (curent_dif > dif_local) dif_local = curent_dif;

            x_local[i] = x_n_local[i];
        }
        MPI_Allreduce(&dif_local, &max_dif, 1, MPI_DOUBLE, MPI_MAX, MPI_COMM_WORLD);
        MPI_Allgather(x_local, local_size, MPI_DOUBLE,
              x, local_size, MPI_DOUBLE,
              MPI_COMM_WORLD);
    } while(max_dif > 1e-8 && it++ < 10000);

    double elapsed = timer.elapsed();;
    double total_elapsed = 0;
    MPI_Reduce(&elapsed, &total_elapsed, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    if(rank == 0) {
        save_results(total_elapsed, it, threads, size, x, debug);
    }

    MPI_Finalize();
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

void save_results(double elapsed, int iterations, int threads, int proccesses, double* x, int debug_flag){
    printf("iterations: %d\n", iterations);
    printf("time: %.12le\n", elapsed);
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
    fprintf(time, "%d,%.12le,%d,%d\n", threads, elapsed, iterations, proccesses);
    fclose(time);
}