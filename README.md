# Workshop 3: Intro to C++ for HPC & Optimization

Requires: GCC (`g++`), Make

Makefile commands for testing and benchmarking the exercises:

```sh
make bench N=256
make test-ex1
make bench-ex1
make test-ex2
make bench-ex2
make test-ex3
make bench-ex3 N=2048 BLOCK=64
```

`make bench-ex1 N=1024 REPS=5` changes the matrix size and number of runs (defaults: 512, 3). Benchmarks exclude initialization time. Exercise 3 uses `BLOCK=64` by default.

Use `make test-solutions` and `make bench-solutions` to run the provided solutions.
