*This project has been created as part of the 42 curriculum by talkhati*

# Fractol

Fractol: is a computer graphics project from the 42 curriculum.
'The goal is to render and explore mathematical fractals using the MiniLibX graphical library'

This project focuses on:

- Understanding fractals

- Working with complex numbers

- Event handling (keyboard & mouse)

- Basic graphics optimization in C

## Supported Fractals

- Mandelbrot

- Julia (with customizable parameters)

## Features

- Real-time fractal rendering

- Infinite zoom using mouse wheel (within system limits)

- Multiple color schemes to show depth

- Smooth window management

- Clean exit using:

- ESC key

- Window close button (X)

## Usage
make
```
./fractol mandelbrot
```
```
./fractol julia 'real' 'imaginary'
```
Examples
```
./fractol julia 0.285 0.01
```
```
./fractol mandelbrot
```

## Controls

- Mouse Wheel → Zoom in / out

- ESC → Exit program

- Window close (X) → Exit program

## Project Structure
```
fractol/
├── Makefile
├── fractol.h
├── src/
│   ├── main.c
│   ├── draw.c
│   ├── handel.c
│   ├── output.c
│   └── zoom.c
└── libft/
└── Readme.md
```

## AI Usage Disclaimer

AI tools were used only as a learning aid, mainly to:

- Brainstorm test cases

- Review logic and edge cases

All implemented code was fully reviewed, understood, and written manually.
No AI-generated code was copy-pasted blindly.

This usage follows the 42 AI guidelines.

## Resources

Here are some resources that helped during this project:

- Fractals

- Wikipedia – Mandelbrot Set

- Wikipedia – Julia Set

- MiniLibX

- 42 MiniLibX documentation

### MiniLibX source code examples

- Math & Complex Numbers

- Complex numbers visualization articles

- man math (C math library)

- Graphics & Optimization

## Pixel rendering techniques

- Color interpolation concepts

- valgrind for memory leaks

## Norm & Requirements

Written in C

No global variables

No memory leaks

Fully norm-compliant

Makefile rules: all, clean, fclean, re
