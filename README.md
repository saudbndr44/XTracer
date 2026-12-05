# XTracer

**XTracer** is a CPU path tracer written in C++. It creates images by simulating how light really behaves: rays are shot from the camera into the scene, bounce around, pick up color and light from the surfaces they hit, and the results are averaged into a final picture. Everything runs on the processor, with no GPU needed.

## Screenshots

<img width="1919" height="1079" alt="image" src="https://github.com/user-attachments/assets/b0a37150-18d4-484e-b6f5-cd7ad6de1f45" />

<img width="1919" height="1079" alt="XTracer render 1" src="https://github.com/user-attachments/assets/d2e8628e-9a87-4313-8a17-80f8e1258306" />

<img width="1919" height="1079" alt="XTracer render 2" src="https://github.com/user-attachments/assets/28c9f80b-89b3-444f-90c6-aa29767f97db" />

<img width="1919" height="1079" alt="XTracer render 3" src="https://github.com/user-attachments/assets/29022556-556f-4c65-8899-261073a840d4" />

## What It Can Do

- **Path tracing:** light is simulated by following rays as they bounce through the scene.
- **Spheres with materials:** each sphere has a color, a roughness (from mirror-like to matte), and an emission value, so a sphere can also act as a light source.
- **Checkerboard floor:** a tiled ground plane that makes reflections and shadows easy to see.
- **Sky lighting:** a ray that hits nothing picks up light from the sky.
- **Progressive rendering:** the image starts noisy and gets cleaner as more frames are accumulated. Accumulation resets when the camera moves.
- **Samples per pixel (SPP):** you can set how many rays are averaged per pixel. More samples give less noise but take longer.
- **Multithreading:** OpenMP spreads the work across all CPU cores.
- **Live camera movement:** movement speed is independent of frame rate, so it feels the same on fast and slow machines.

## How It Works (Short Version)

1. For every pixel, a ray is sent from the camera into the scene.
2. When the ray hits an object, it bounces in a new direction that depends on the material's roughness.
3. As it bounces, the ray keeps track of how much light it can still carry, and it picks up light from emissive objects or the sky.
4. The colors from many rays per pixel are averaged together.
5. Each new frame is blended into the previous ones, so the picture improves over time.

## Requirements

- A C++ compiler with OpenMP support: [your compiler]
- The window library included in the project (`lib/window.h`)

## Build and Run

### Windows:
- `g++ -std=c++17 -pthread -O3 -march=native -fopenmp -ffast-math -fno-math-errno -flto -Wall -Ilibs main.cpp -o main.exe -lgdi32 -lSDL3`

## Controls

- WASD for movement, mouse for looking around

## Project Structure

- `lib/window.h`: handles the window and displaying the image
- [main source file]: the ray tracer itself

## Future Ideas

- Adding a denoiser, cubes and triangles