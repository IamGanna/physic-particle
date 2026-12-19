# Lab 7: 2D Particle Collision Simulation

- Course: Computer Animation (2110512), Chulalongkorn University
- Author: Kantinun Sucharitkul

A fullscreen 2D particle simulation in C++ and OpenGL. Particles move inside a box, bounce off the walls, and collide with each other. Click anywhere to add a new particle.

## Screenshot

To show a screenshot here, run the program, press Win+Shift+S to capture the screen, save the image as `screenshot.png` in this folder, and add this line under this heading:

```
![Particle simulation](screenshot.png)
```

## Controls

| Input | Action |
|-------|--------|
| Left click | Add a particle at the mouse position |
| Esc | Quit |

The program starts with 2 particles. Each time you add one, the console prints the new total.

## How It Works

Each frame runs four steps:

1. Move: every particle moves by its velocity times the time step (`dt = 0.016`). Velocity is multiplied by 0.9999 each frame, so particles slow down very slowly.
2. Wall bounce: if a particle crosses a wall of the 40 x 30 box, it is pushed back inside and its velocity on that axis is flipped.
3. Collision: overlapping particles are pushed apart, then their velocities change with an elastic collision. Elastic means no energy is lost. Heavier particles move less than lighter ones.
4. Render: each particle is drawn as a filled circle.

### Spatial grid

Checking every pair of particles gets slow as the count grows (N particles means about N x N checks). The grid makes this faster. The box is split into square cells, each twice the size of the largest particle radius. Each particle only checks particles in its own cell and the 8 cells around it.

### Particles

New particles get a random mass from 0.5 to 3.0 and a random starting velocity. Bigger mass means a bigger radius (`0.3 + 0.1 x mass`). The color shows the mass:

| Color | Mass |
|-------|------|
| Blue | below 1.0 |
| Yellow | 1.0 to 2.0 |
| Red | 2.0 and above |

## Files

```
lab_7/
├── main.cpp            # Window, input, simulation loop, collisions
├── particle.h          # Particle struct (position, velocity, mass, radius)
├── grid.h              # Spatial grid for collision checks
├── renderer.h          # Draws a filled circle
├── include/            # GLFW, GLAD, and KHR headers
├── src/glad.c          # GLAD OpenGL loader
└── lib-mingw-w64/      # GLFW library for MinGW-w64
```

GLFW opens the window and reads the mouse and keyboard. GLAD loads the OpenGL functions.

## Build and Run

Needs Windows and the MinGW-w64 `g++` compiler (for example from MSYS2 UCRT64 or WinLibs).

From the `lab_7` folder:

```
g++ main.cpp src/glad.c -Iinclude -Llib-mingw-w64 -lglfw3 -lopengl32 -lgdi32 -o sim.exe
.\sim.exe
```

GLFW is linked statically with this command, so `glfw3.dll` is not needed next to `sim.exe`.

## Known Issues

- Vsync is off. `glfwSwapInterval(0.5)` in `main.cpp` becomes `glfwSwapInterval(0)`, because the function takes an integer. Since the time step is fixed per frame, the simulation runs faster on faster computers.
