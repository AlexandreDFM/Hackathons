# CodeContest

A collection of competitive programming solutions in multiple languages (C, C++, and Haskell). This repository contains various implementations and optimizations for algorithm problems.

## 📋 Repository Structure

```
CodeContest/
├── c/                   # C language implementations
│   ├── solution.c       # Main C solution
│   ├── better.c         # Improved C version
│   ├── better-c.c       # Enhanced C variant
│   ├── fast.c           # Performance-optimized version
│   ├── optimized.c      # Highly optimized implementation
│   ├── gianni-better.c  # Alternative implementation
│   └── c_version/       # C version with custom library
│       ├── main.c       # Entry point
│       └── libisograd.h # Custom library header
├── cpp/                 # C++ language implementations
│   ├── main.cpp         # Main C++ solution
│   ├── better.cpp       # Improved C++ version
│   └── new.cpp          # Alternative C++ implementation
├── haskell/             # Haskell language implementation
│   └── solution.hs      # Haskell solution
├── docs/                # Documentation and test data
│   ├── RESULT.md        # Results and benchmarks
│   ├── NOTICE.md        # Project notices
│   └── sample/          # Test data
│       ├── input1.txt
│       ├── input2.txt
│       ├── output1.txt
│       └── output2.txt
└── .gitignore

```

## 🚀 Getting Started

### C Solutions

#### Compilation
```bash
cd c/

# Simple compilation
gcc -o solution solution.c
gcc -O2 -o fast fast.c        # Optimized compilation
gcc -O3 -o optimized optimized.c  # Maximum optimization

# With custom library
gcc -o c_version c_version/main.c
```

#### Running
```bash
./solution < ../docs/sample/input1.txt
./fast < ../docs/sample/input1.txt
./optimized < ../docs/sample/input1.txt
```

### C++ Solutions

#### Compilation
```bash
cd cpp/

# Standard compilation
g++ -o solution main.cpp
g++ -O2 -o solution main.cpp  # Optimized
g++ -O3 -std=c++17 -o solution main.cpp  # Max optimization with C++17
```

#### Running
```bash
./solution < ../docs/sample/input1.txt
```

### Haskell Solution

#### Compilation & Running
```bash
cd haskell/

# Using GHC
ghc -O2 solution.hs
./solution < ../docs/sample/input1.txt

# Or directly with runhaskell
runhaskell solution.hs < ../docs/sample/input1.txt
```

## 📊 Solutions Overview

| Language | Files | Variants | Status |
|----------|-------|----------|--------|
| **C** | 8 | Multiple optimization levels | ✅ Complete |
| **C++** | 3 | Standard, improved, alternative | ✅ Complete |
| **Haskell** | 1 | Functional approach | ✅ Complete |

## 🔍 Solution Descriptions

### C Implementations
- **solution.c**: Base implementation following standard C practices
- **better.c**: Improved version with better algorithm efficiency
- **better-c.c**: Enhanced variant with additional optimizations
- **fast.c**: Performance-focused version with speed optimizations
- **optimized.c**: Highly optimized for competitive programming
- **gianni-better.c**: Alternative approach by contributor Gianni
- **c_version/**: Modular version using custom library (libisograd.h)

### C++ Implementations
- **main.cpp**: Primary C++ solution with standard library utilities
- **better.cpp**: Improved version leveraging C++ features
- **new.cpp**: Modern C++ approach (possibly C++11/17 features)

### Haskell Implementation
- **solution.hs**: Functional programming approach to the problem

## 📈 Performance Notes

For competitive programming, typically:
- **C**: Use `-O2` or `-O3` flags for optimal performance
- **C++**: Use `-O2` with `std=c++17` for best results
- **Haskell**: Use `-O2` flag during compilation

## 📝 Test Data

Sample test cases are located in `docs/sample/`:
- `input1.txt` and `input2.txt`: Input test cases
- `output1.txt` and `output2.txt`: Expected outputs

## 📄 Additional Documentation

- **RESULT.md**: Contains results, benchmarks, and performance comparisons
- **NOTICE.md**: Project notices and important information

## 🛠️ Development Notes

All solutions have been organized and versioned with semantic commits for easy tracking of changes and improvements across different language implementations.

### Recent Changes
- Organized solutions by programming language
- Created modular structure for better navigation
- Added comprehensive documentation
- Implemented proper Git versioning with conventional commits

## 📌 Version Control

Commit history is organized by feature:
- `feat(c)`: C language solutions
- `feat(cpp)`: C++ language solutions
- `feat(haskell)`: Haskell language solution
- `docs`: Documentation and test data
- `chore`: Configuration and maintenance

## 👨‍💻 Usage Tips

1. **For quick testing**: Use a basic version first (`solution.c`, `main.cpp`, `solution.hs`)
2. **For optimization**: Try `optimized.c` or compile with `-O3` flags
3. **For learning**: Compare different implementations in the same language
4. **For benchmarking**: Check `docs/RESULT.md` for performance metrics

## 📖 License

See NOTICE.md for project information and licensing details.

---

**Happy coding and good luck in competitions!** 🎯
