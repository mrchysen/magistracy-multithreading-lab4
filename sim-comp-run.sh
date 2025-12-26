#!/bin/bash

for n in 1024 2048 4096 8192
do
    echo g++ sim.cpp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -DMATHSIZE=$n -o ./bin/sim$n
	g++ sim.cpp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -DMATHSIZE=$n -o ./bin/sim$n
done

cd ./bin

for n in 1024 2048 4096 8192
do
    echo ./sim$n 0
	./sim$n 0
done