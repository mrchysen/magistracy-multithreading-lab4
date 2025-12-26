#!/bin/bash

echo g++ data_generator.cpp foldercreater/foldercreater.cpp -I foldercreater.cpp -o ./bin/gen
g++ data_generator.cpp foldercreater/foldercreater.cpp -I foldercreater.cpp -o ./bin/gen

cd ./bin

for n in 1024 2048 4096 8192
do
    for threads in 1 2 4 8 16
    do
    echo ./gen $n $threads 
    ./gen $n $threads 
    done
done