# MPI Mandelbrot Set Parallel Implementation

This project implements parallel computation of the Mandelbrot set using MPI with two different task scheduling strategies: static and dynamic assignment.

This project compares two parallelization approaches:
- **Static Scheduling**: Work is divided evenly among processes upfront
- **Dynamic Scheduling**: Work is distributed on-demand using a master-worker pattern

## Files

- `Mandelbrotseq.c` - Sequential (baseline) implementation
- `mandelbrot_static.c` - MPI implementation with static scheduling
- `mandelbrot_dynamic.c` - MPI implementation with dynamic scheduling
- `create_graphs.py` - Python script to generate performance graphs
- `Makefile` - Build configuration

## Requirements

- MPI implementation (OpenMPI, MPICH, or MS-MPI)
- GCC compiler
- Python 3 with matplotlib (for graph generation)
- Make (optional, for easier compilation)

## Compilation

### Linux/Mac (with mpicc):
```bash
make
```

### Windows (MS-MPI):
```powershell
# Sequential version
gcc -Wall -O2 -o mandelbrot_seq.exe Mandelbrotseq.c

# Static scheduling (MPI)
gcc -Wall -O2 -I"C:\Program Files (x86)\Microsoft SDKs\MPI\Include" -o mandelbrot_static.exe mandelbrot_static.c "C:\Program Files (x86)\Microsoft SDKs\MPI\Lib\x64\msmpi.lib"

# Dynamic scheduling (MPI)
gcc -Wall -O2 -I"C:\Program Files (x86)\Microsoft SDKs\MPI\Include" -o mandelbrot_dynamic.exe mandelbrot_dynamic.c "C:\Program Files (x86)\Microsoft SDKs\MPI\Lib\x64\msmpi.lib"
```

## Running the Programs

### Sequential Version
```bash
./mandelbrot_seq        # Linux/Mac
.\mandelbrot_seq.exe    # Windows
```

### Static Scheduling (MPI)
```bash
mpirun -np 4 ./mandelbrot_static        # Linux/Mac
mpiexec -n 4 .\mandelbrot_static.exe    # Windows
```

### Dynamic Scheduling (MPI)
```bash
mpirun -np 4 ./mandelbrot_dynamic       # Linux/Mac
mpiexec -n 4 .\mandelbrot_dynamic.exe    # Windows
```

Replace `4` with the desired number of processes.

## Output

Each program generates:
- A PGM image file (`mandelbrot.pgm`, `mandelbrot_static.pgm`, `mandelbrot_dynamic.pgm`)
- Performance statistics (average execution time over 10 trials)

## Performance Analysis

To generate performance graphs:
```bash
python create_graphs.py
```

This creates:
- `speedup_graph.png` - Speedup comparison
- `efficiency_graph.png` - Efficiency comparison


