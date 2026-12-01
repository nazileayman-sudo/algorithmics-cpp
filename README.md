# Algorithmics – C++ Problem Solving Portfolio

## Overview
This repository consolidates algorithmic problem-solving projects implemented in C++. It covers multiple algorithm design techniques, complexity-aware implementation, and experimental evaluation. The project demonstrates the ability to translate problem statements into efficient, well-structured solutions.

## Features
- **Multiple practice modules (P2-P5)**: independent algorithmic problems organized by topic.
- **Algorithm design techniques**: divide and conquer, greedy strategies, backtracking/branch-and-bound, and optimization-oriented approaches depending on the module.
- **Experimental evaluation**: data files and scripts for measuring behavior and performance.
- **Reproducible structure**: source code, sample inputs, and module-level documentation.

## Technologies
- C++
- CMake / Make
- Shell scripts for experiments
- CSV/DAT datasets for benchmarking

## Project Structure
```text
algorithmics-cpp/
├── src/
│   ├── p2/         # Practice 2 solutions and experiments
│   ├── p3/         # Practice 3 solutions and experiments
│   ├── p4/         # Practice 4 solutions and experiments
│   └── p5/         # Practice 5 solutions and experiments
├── docs/           # Consolidated documentation
├── .gitignore
└── README.md
```

## Installation
### Prerequisites
- C++17-compatible compiler
- CMake 3.16+ or Make
- Bash (optional, for experiment scripts)

### Clone
```bash
git clone <repository-url>
cd algorithmics-cpp
```

## Build
Build individual modules according to their local build files. Example with CMake:

```bash
cmake -S src/p2 -B build/p2
cmake --build build/p2
```

Example with Make (where available):

```bash
cd src/p5/el_viaje_del_heroe_implementar
make
```

## Usage
Run the compiled binaries with the corresponding input/data files. Example:

```bash
./build/p2/main
```

For script-driven experiments:

```bash
bash src/p4/script.sh
```

## Learning Outcomes
- Applied algorithm design techniques to diverse computational problems.
- Evaluated time/space complexity and practical performance.
- Implemented and debugged C++ solutions with structured data inputs.
- Developed rigorous problem-solving habits relevant to technical interviews.

## Future Improvements
- Add a top-level CMake build for all practices.
- Standardize input/output formats and naming conventions.
- Add automated tests and benchmark reports.
- Document complexity and design decisions per module.

## Attribution
See [ATTRIBUTION.md](ATTRIBUTION.md) for course/student attribution notes.

## License
This project is licensed under the MIT License. See [LICENSE](LICENSE).
