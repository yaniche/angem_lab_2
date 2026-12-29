# Lab 2 — Rotating Wireframe Cube

[Lab report (PDF, in Russian)](lab2_report.pdf) · [Open the animation](cube.gif)

![A wireframe cube rotating around the Y axis](cube.gif)

This C++17 program renders a cube with eight vertices and twelve edges. It uses perspective projection, clips edges to the camera's view and draws each visible segment with Bresenham's algorithm.

The math module computes the model-view-projection matrix. `MvpBuilder` caches the product of the projection and view matrices, then applies the rotation for each frame.

## Build and run

Run `make run` with GNU Make and g++ to generate 96 PGM frames in `frames/`. Run `make animation` with FFmpeg installed to rebuild the four-second GIF.
