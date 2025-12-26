#!/bin/bash

set -e

for n in 1024 2048 4096 8192
do
    echo mpic++ mpi_sim.cpp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -DMATHSIZE=$n -o ./bin/msim$n
	mpic++ mpi_sim.cpp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -DMATHSIZE=$n -o ./bin/msim$n
done

cd ./bin

for n in 1024 2048 4096 8192
do
    for proccess in 2 4 8 16
    do
    echo mpirun -np $proccess -maxtime 15 msim$n 0
    mpirun -np $proccess -maxtime 15 msim$n 0
    done
done