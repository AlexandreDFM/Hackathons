# CodeContest — covering circles with polygons

🇬🇧 Solutions to an optimisation exercise from an online coding contest (May 2026). Given `N` circles and a budget of `S` segments, output simple polygons that contain every circle while keeping the total polygon area as small as possible. The score is `circle area / polygon area`, normalised to 1 000 000.

🇫🇷 Solutions d'un exercice d'optimisation d'un concours de programmation en ligne (mai 2026). À partir de `N` cercles et d'un budget de `S` segments, il faut produire des polygones simples qui contiennent tous les cercles avec l'aire totale la plus petite possible. Le score vaut `aire des cercles / aire des polygones`, ramené sur 1 000 000.

<p align="center"><img src="docs/img/example3.svg" alt="Example 3: five circles covered by two polygons" width="360"></p>

Full statement (French) with examples: [`docs/NOTICE.md`](docs/NOTICE.md).

## Solutions

The same problem was solved several times, from a single bounding rectangle to clustering and polygon simplification.

| File | Language | Approach |
|---|---|---|
| [`c/solution.c`](c/solution.c) | C | One axis-aligned bounding rectangle around every circle |
| [`c/better.c`](c/better.c), [`c/better-c.c`](c/better-c.c), [`c/fast.c`](c/fast.c), [`c/optimized.c`](c/optimized.c) | C | Greedy: tight rectangles around the largest isolated circles, then one bounding rectangle for the remaining ones |
| [`c/c_version/main.c`](c/c_version/main.c) | C | Copy of `better-c.c` with its stub header |
| [`cpp/main.cpp`](cpp/main.cpp) | C++ | Clusters of circles, one rectangle or convex hull per cluster |
| [`cpp/better.cpp`](cpp/better.cpp) | C++ | Clusters + convex hull simplified with Douglas–Peucker |
| [`cpp/new.cpp`](cpp/new.cpp) | C++ | Same, with an extra pass that optimises polygon vertices |
| [`cpp/gianni-better.cpp`](cpp/gianni-better.cpp) | C++ | Same pipeline + minimum-area oriented rectangle: version shared for testing by [Gianni Tuero (@xJundo)](https://github.com/xJundo) |
| [`haskell/solution.hs`](haskell/solution.hs) | Haskell | Port of the full pipeline (clusters, convex hull, Douglas–Peucker, oriented rectangle) |

## Result

The recorded submission scored **4 498 057** over the 11 datasets of the platform: see [`docs/RESULT.md`](docs/RESULT.md).

## Build and run

The contest platform provided its own headers. `c/c_version/libisograd.h` is an empty stand-in for the C one.

```sh
# C
gcc -O2 -Ic/c_version -o solution c/solution.c -lm
./solution < docs/sample/input1.txt

# C++ (main.cpp only needs an empty exercise.hpp)
mkdir -p stub && touch stub/exercise.hpp
g++ -std=c++17 -O2 -Istub -o solution cpp/main.cpp
./solution < docs/sample/input1.txt

# Haskell
runhaskell haskell/solution.hs < docs/sample/input1.txt
```

`cpp/better.cpp`, `cpp/new.cpp` and `cpp/gianni-better.cpp` plug into the platform's `ContestExerciseImpl` class and only build inside the contest environment.

Samples (`docs/sample/`) are examples 2 and 3 of the statement: `inputN.txt` with a valid `outputN.txt`.

## Credits

- [Gianni Tuero (@xJundo)](https://github.com/xJundo) shared a version, `cpp/gianni-better.cpp`, to test against.
