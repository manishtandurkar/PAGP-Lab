# Commands to Run Programs (Linux)

### Setup (Ubuntu/Debian, once)
```
sudo apt install build-essential openmpi-bin libopenmpi-dev libgd-dev
```

### OpenMP programs
```
g++ -fopenmp <file>.cpp -o prog
./prog
```
Use gcc instead of g++ for C files.

### OpenMP programs using images (libgd)
```
g++ -fopenmp <file>.cpp -o prog -lgd
./prog input.png output.png
```
-lgd must come after the source file, or linking fails on Ubuntu.

### MPI programs
```
mpic++ <file>.cpp -o prog
mpirun -np 4 ./prog
```
Use mpicc for C files. If the machine has fewer than 4 cores, add --oversubscribe after mpirun.

### OpenACC programs
```
gcc -fopenacc <file>.c -o prog
./prog
```
Without a GPU it runs on the CPU.
