# SFML Bouncing Shapes

Circles and rectangles that bounce off the window edges, each labelled with its name. The window, font and shapes are all loaded from `config.txt`.

Written in C++17 with SFML 3.

## Build and run (macOS)

Install SFML:

```sh
brew install sfml
```

The font is not included. Put `Cardot.ttf` in this folder, or use any other `.ttf` and change the filename in `config.txt`.

Then compile and run:

```sh
g++ -std=c++17 sfml-bouncing-shapes.cpp -o bouncing-shapes \
  -I"$(brew --prefix sfml)/include" -L"$(brew --prefix sfml)/lib" \
  -lsfml-graphics -lsfml-window -lsfml-system
./bouncing-shapes
```

## Configuration

Edit `config.txt` to change the scene without recompiling. `Window` must come first and `Font` second. Names cannot contain spaces.

```
Window    width height
Font      file size r g b
Circle    name x y speedX speedY r g b radius
Rectangle name x y speedX speedY r g b width height
```

Positions are the center of each shape, in pixels. Speeds are in pixels per frame.