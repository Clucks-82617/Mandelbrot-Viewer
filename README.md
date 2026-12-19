# Mandelbrot Viewer

A C++ Mandelbrot set visualiser built using SFML. This is a personal project I'm developing to improve my understanding of C++, further maths and graphics with C++

# Quick Start

### Requirements

- C++17 compatible compileder
- CMake 
- SFML 3

### Building

Clone this repository:

```bash
git clone https://github.com/Clucks-82617/Mandelbrot-Viewer.git 
cd Mandelbrot-Viewer
```

Configure and build with CMake:

```bash
mkdir build && cd build
cmake ..
cmake --build .
```
On Linux:

```bash
./build/Mandelbrot
```

On Windows, just run the generated .exe file in the build dir

### Controls

- Zoom with + and -
- Move with arrow keys


## Current Features
- Generates and displays the Mandelbrot set
- Maps screen coordinates to the complex plane
- Determines whether complex coordinates diverge using iterative calculations
- Colours the set based on the number of iterations before divergence
- Supports zooming into the fractal
- Working on cardioid detecting (currently have the period-1 cardioid detection working in the optimisations branch)

## Planned Features
- Improve the colour gradient 
- Implement mouse-controlled zooming
- Improve rendering performance
- Add other sets (julia set)
