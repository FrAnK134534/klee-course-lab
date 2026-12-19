# KLEE Course Lab

Symbolic execution exercises on a small maze and binary search tree in C.

## Coursework

Based on the [FudanSELab KLEE teaching lab](https://github.com/FudanSELab/SQAT-klee-lab). The course exercises compare the behavior of small C programs under symbolic and concrete inputs.

| Files in `demo/src/` | Exercise |
| --- | --- |
| `maze_klee.c`, `maze_replay.c` | Maze model and replay exercise |
| `bst_klee_original.c`, `bst_klee_fixed.c`, `bst_fixed.c` | Binary search tree comparison |

The original classroom examples, Makefile and container setup are included for context. The supplied Makefile targets Clang 11 and the Dockerfile references the KLEE course environment. Generated LLVM files, executables and result directories are excluded.
