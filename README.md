# Sorting Algorithms Visualizer

A terminal-based visualization of three sorting algorithms written in C++.
The program animates every comparison and element movement directly in the
terminal using ANSI escape sequences, with no graphics libraries.

## Demo

Each algorithm sorts a shuffled array of numbers from 1 to 9.

**Bubble sort**

![Bubble sort](assets/bubble-sort.gif)

**Insertion sort**

![Insertion sort](assets/insertion-sort.gif)

**Quick sort**

![Quick sort](assets/quick-sort.gif)

## How it works

Frames are rendered one by one in the terminal:

- Every frame is kept in a buffer queue (`Sort_analys::buffer`).
- `compare()` highlights two compared elements in red and yellow.
- `destination()` highlights the target position of a move in red and green.
- Swap and insert operations are animated as a sequence of frames.
- `system("clear")` clears the screen between frames, and `usleep()` adds a
  short delay that produces the animation effect.
- Colors come from ANSI escape sequences (`\033[31m`, `\033[32m`, `\033[33m`).

## Algorithms

| Algorithm | Best | Average | Worst | Stable |
|-----------|----------|----------|----------|--------|
| Bubble sort | O(n) | O(n^2) | O(n^2) | Yes |
| Insertion sort | O(n) | O(n^2) | O(n^2) | Yes |
| Quick sort | O(n log n) | O(n log n) | O(n^2) | No |

## Requirements

- Linux or macOS (`unistd.h` and `system("clear")` are used)
- A C++17 compiler such as g++ or clang++
- A terminal that supports ANSI escape sequences

## Build and run

```sh
g++ -std=c++17 main.cpp -o main
./main
```

## Configuration

Behavior is controlled by macros at the top of `main.cpp`:

- `MAX_NUMBER` — array size (values are `1..MAX_NUMBER`)
- `CELL_BETWEEN` — spacing between printed numbers
- `DELAY_BETWEEN_FRAMES` — delay between animation frames, in microseconds
- `DELAY_BETWEEN_SORTS` — pause between sorts, in seconds

## Project structure

```
.
├── main.cpp             # source code
├── assets/              # demo GIFs
│   ├── bubble-sort.gif
│   ├── insertion-sort.gif
│   └── quick-sort.gif
└── README.md
```
