# SPGE (Spikte's Graphic Engine)

A small 3D engine I'm writing from scratch in C++ and OpenGL, with an ImGui interface.

Also use it to implement the assignments of:
* Keenan Crane's [Discrete Differential Geometry course](https://brickisland.net/DDGSpring2022/).
* Damien Rhomer's [Computer Animation course](https://graphicscomputing.fr/course/2023_2024/inf585/)

## Demo

Try it in your browser: **https://spikte.github.io/spge/**

It works better on Chrome. There are still some bugs, so if you get stuck, reload the page.

Controls:
- Right click + drag: rotate
- Scroll: zoom
- Left click: select a face, edge or vertex

### Bunny

Select parts of the mesh, then apply the star, closure, link or boundary operators.

![Bunny demo](./doc/bunny_demo.png)

### Bouncing balls

![Bouncing balls demo](./doc/bouncing_ball_demo.png)

### Cauldron

Smoke and bubbles made with the particle system.

![Cauldron demo](./doc/cauldron_demo.png)

## Build

You need a C++20 compiler, `make` and GLFW.

```bash
make
./bin/spge
```

For the web version, you need [Emscripten](https://emscripten.org/):

```bash
make serve
```

Then open http://localhost:8000.
