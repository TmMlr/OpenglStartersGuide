# A Starter's Guide to OpenGL

[Read the paper (PDF)](SJ2627.5EHIF.Mueller.Timon.OpenGL.pdf) · [View the AsciiDoc source](paper/src/main/asciidoc/opengl.adoc)

Follow the guide from drawing your first triangle to moving a camera through a 3D scene. The examples start in [main.cpp](example/main.cpp) and continue in [example/raii](example/raii/).

## Run the first example

Use a Linux desktop with OpenGL 3.3 support. Run all commands from the repository root.

With Nix, run `nix develop`. On Debian or Ubuntu without Nix, install the dependencies once with

```sh
sudo apt install build-essential cmake libglfw3-dev libgl-dev libglm-dev
```

Build both programs and run the first example.

```sh
cmake -S example -B build
cmake --build build
./build/triangle
```

You should see a coloured triangle. Hold Space to see its edges and press Escape to quit.

## Try the other examples

| Command | What to try |
| --- | --- |
| `./build/triangle --rectangle` | Hold Space to see the two triangles that form the rectangle. |
| `./build/triangle-raii` | Hold B to dim the colours or S, R and T to scale, rotate and move the triangle. |
| `./build/triangle-raii --rectangle` | Try the same controls on a rectangle. |
| `./build/triangle-raii --texture` | Hold F to smooth the checkerboard. |
| `./build/triangle-raii --spaces` | Hold O for orthographic projection, C for clipping or X for depth testing. |
| `./build/triangle-raii --camera` | Move with WASD, drag with the left mouse button to look around, scroll to zoom and press R to reset. |

After editing the C++ code, run `cmake --build build` again.

## Rebuild the paper

Both builds produce `SJ2627.5EHIF.Mueller.Timon.OpenGL.pdf` with code snippets from the examples.

| Build | Command | Output folder |
| --- | --- | --- |
| Nix | `nix build .#paper -o result-paper` | `result-paper/` (read-only) |
| Maven with a JDK and Maven Central access | `(cd paper && ./mvnw)` | `paper/target/asciidoc/pdf/` |
