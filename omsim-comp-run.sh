#!/bin/bash

set -e

for n in 1024 2048 4096 8192
do
    echo mpic++ omp_mpi_sim.cpp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -fopenmp -DMATHSIZE=$n -o ./bin/omsim$n
	mpic++ omp_mpi_sim.cpp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -fopenmp -DMATHSIZE=$n -o ./bin/omsim$n
done

cd ./bin

for n in 1024 2048 4096 8192
do
    for proccess in 2 4 8 16
    do
        for threads in 2 4 8 16
        do
        echo mpirun -np $proccess -maxtime 15 omsim$n 0 $threads
        mpirun -np $proccess -maxtime 15 omsim$n 0 $threads
        done
    done
done