# Simple iteration method (aka sim)

## Folder structure

Binary file of sim.cpp need to be with folder `./[size]_[proc_count]/`
In this folder must be files `m.dat` and `vec.dat`

## Compilation sim.cpp

`g++ sim.cpp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -DMATHSIZE=4096 -o ./bin/sim4096.exe`

`g++ sim.cpp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -DMATHSIZE=3 -o ./bin/sim3`

## Run sim.cpp

`./sim3 0`

- 0 - debug off (other int = debug on)

# About data_generator.cpp

## Complie data_generator.cpp

`g++ data_generator.cpp foldercreater/foldercreater.cpp -I foldercreater.cpp -o ./bin/gen.exe`

`g++ data_generator.cpp foldercreater/foldercreater.cpp -I foldercreater.cpp -o ./bin/gen`

## Run data_generator.cpp

`./gen 1024 1` 

- 1024 - matrix and vector size
- 1 - count of threads

# About omp_sim.cpp

## Complie omp_sim.cpp

`g++ omp_sim.cpp -fopenmp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -DMATHSIZE=1024 -o ./bin/osim1024.exe`

`g++ omp_sim.cpp -fopenmp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -DMATHSIZE=4096 -o ./bin/osim4096`

## Run omp_sim.cpp

`./osim4096.exe 0 2` 

- 0 - debug off (other int = debug on)
- 2 - count of threads