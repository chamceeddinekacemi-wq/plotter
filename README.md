# plotter

A small C graph plotter that uses SDL2 to draw math expressions entered by the user and TinyExpr to parse and evaluate them.

## Showcase

<p align="center">
  <img src="assets/showcase-abs*tan.bmp" alt="Absolute sine tangent showcase" width="88%">
</p>
<p align="center"><code>sqrt(abs(sin(x))) * tan(x)</code></p>

<p align="center">
  <img src="assets/showcase-sin-cos-x.bmp" alt="Sine cosine x showcase" width="88%">
</p>
<p align="center"><code>sin(x) * cos(x) * x</code></p>

<p align="center">
  <img src="assets/showcase-harmonic.bmp" alt="Harmonic showcase" width="88%">
</p>
<p align="center"><code>sin(x) + sin(3*x)/3 + sin(5*x)/5</code></p>

## Features

- Parse user-entered expressions with TinyExpr
- Plot expressions like `x^2`, `sin(x)`, `2*x+5`, and `sqrt(x)`
- Simple centered cartesian grid
- Horizontal and vertical scaling for easier viewing

## Project Structure

```text
plotter/
├── plot
├── README.md
├── assets/
│   ├── showcase-abs*tan.bmp
│   ├── showcase-harmonic.bmp
│   └── showcase-sin-cos-x.bmp
├── source/
│   └── plot.c
├── tinyexpr.c
└── tinyexpr.h
```

## Build

Build the interactive plotter:

```bash
gcc source/plot.c tinyexpr.c -o plot $(sdl2-config --cflags --libs) -lm
```

## Usage

Run the plotter:

```bash
./plot
```

Then enter an expression such as:

```text
sin(x)
sin(x) * cos(x) * x
sin(x) + sin(3*x)/3 + sin(5*x)/5
sqrt(abs(sin(x))) * tan(x)
```

## Allowed Expressions

- Variable: `x`
- Operators: `+`, `-`, `*`, `/`, `^`, `%`
- Parentheses: `( )`
- Functions: `sin(x)`, `cos(x)`, `tan(x)`, `sqrt(x)`, `log(x)`, `ln(x)`, `abs(x)`

## Notes

- Trigonometric functions use radians.
- The plotter uses simple scaling factors so waves like `sin(x)` are easier to see.
- The preview images in `assets/` are included for the GitHub README showcase.
