# Algorithmics (C++)

This repository contains the C++ work I did for an algorithmics course. It is organized by practice block (P2–P5), with a mix of divide-and-conquer, greedy, backtracking and branch-and-bound problems.

## What's inside

- `src/p2/`: divide-and-conquer exercises (maximum subarray, etc.).
- `src/p3/`: greedy heuristics for the traveling salesman problem (nearest neighbor, nearest insertion).
- `src/p4/`: graph coloring with backtracking and branch-and-bound.
- `src/p5/`: dynamic programming and pathfinding exercises.
- Each block has its own data files and, in some cases, a `CMakeLists.txt` or `Makefile`.

## Build

Some blocks have their own CMake build, for example:

```bash
cmake -S src/p2 -B build/p2
cmake --build build/p2
```

For `p5`, use the Makefile:

```bash
cd src/p5/el_viaje_del_heroe_implementar
make
```

## Run

Run the compiled binary with the matching input file, for example:

```bash
./build/p2/main
```

## Notes

The code is from different practice sessions, so the style is not perfectly uniform. I kept the original file layout and data files so the examples still work.

## Contributors

This project was developed collaboratively by:

- Ayman Nazile El Atifi
- Aaron Bazley Rysdale
- Maria Alejandra Aranda Zúñiga
- Fabio Pugliese Villegas

Work was divided among team members and later integrated into the final project.

## License

MIT — see [LICENSE](LICENSE).
