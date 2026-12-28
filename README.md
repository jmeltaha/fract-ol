# Fract-ol

A graphics project from the 42 curriculum that visualizes the Mandelbrot and Julia fractals in C using MiniLibX on Linux and X11.

## Features

- Renders Mandelbrot and Julia sets using iterative complex-number calculations.
- Supports custom Julia parameters as well as a default Julia set.
- Zooms with the mouse wheel and pans with the arrow keys.
- Uses an in-memory image buffer to display the pixels.

## Build on Linux

Install a C compiler, Make, and the X11 development libraries. On Debian or Ubuntu:

```bash
sudo apt install build-essential xorg libxext-dev libbsd-dev
git clone https://github.com/42Paris/minilibx-linux.git
make -C minilibx-linux
make
```

The graphics library is a separate dependency; its source and binaries are not bundled here.

## Run

```bash
./fractol mandelbrot
./fractol julia
./fractol julia -0.70176 -0.3842
```

Use the arrow keys to pan, the mouse wheel to zoom, and Esc to close.

## About this copy

A source-only portfolio copy of the original project; generated build files and the local graphics-library checkout are excluded. The C source files and Makefile are preserved. The graphical build has not been rerun for this portfolio copy.
