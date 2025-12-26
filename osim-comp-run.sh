#!/bin/bash

set -e

for n in 1024 2048 4096 8192
do
	echo g++ omp_sim.cpp -fopenmp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -DMATHSIZE=$n -o ./bin/osim$n 
    g++ omp_sim.cpp -fopenmp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -DMATHSIZE=$n -o ./bin/osim$n 
done

cd ./bin

for n in 1024 2048 4096 8192
do
    for threads in 2 4 8 16 32
    do
    echo ./osim$n 0 $threads 
    ./osim$n 0 $threads 
    done
done