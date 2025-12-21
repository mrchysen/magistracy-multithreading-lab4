# Simple iteration method (aka sim)

## Folder structure

Binary file of sim.cpp need to be with folder `./[size]_[proc_count]/`
In this folder must be files `m.dat` and `vec.dat`

## Compilation

`g++ sim.cpp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -DMATHSIZE=3 -o ./bin/sim.exe`

`g++ sim.cpp timer/timer.cpp reader/reader.cpp foldercreater/foldercreater.cpp -I timer -I reader -I foldercreater.cpp -DMATHSIZE=3 -o ./bin/sim3`