# A Starter's Guide to OpenGL

[Illustrated PDF](opengl-preview.pdf) · [AsciiDoc source](paper/src/main/asciidoc/opengl.adoc)

## Chapter 5 – Transformations

From the repository root, build and run this chapter on Linux.

```sh
cmake -S example -B build
cmake --build build
./build/triangle-raii
```

Combine S, R and T to scale, rotate and translate. Press Escape to quit.

## Chapter checkpoints

Each commit includes the guide, PDF and programs up to that chapter. To revisit the first chapter, run `git switch --detach chapter-1` and repeat the build commands in its README. Use `git switch main` to return to the complete guide.

| Tag | Chapter | Run after building | Try it |
| --- | --- | --- | --- |
| `chapter-1` | [Introduction](paper/src/main/asciidoc/chapters/01-introduction.adoc) | `./build/triangle` | Hold Space for wireframe. |
| `chapter-2` | [Vertex buffers and the VAO](paper/src/main/asciidoc/chapters/02-buffers.adoc) | `./build/triangle --rectangle` | Hold Space to see the shared edge. |
| `chapter-3` | [Shaders and uniforms](paper/src/main/asciidoc/chapters/03-shaders.adoc) | `./build/triangle-raii` | Hold B to dim the colours. |
| `chapter-4` | [Textures](paper/src/main/asciidoc/chapters/04-textures.adoc) | `./build/triangle-raii --texture` | Hold F to smooth the checkerboard. |
| `chapter-5` | [Transformations](paper/src/main/asciidoc/chapters/05-transformations.adoc) | `./build/triangle-raii` | Combine S, R and T to scale, rotate and translate. |

## Dependencies

Use a Linux desktop with OpenGL 3.3 core support, CMake 3.16+, a C++17 compiler, GLFW 3.3+ and GLM.
The example uses Linux OpenGL headers and direct linking. On Debian or Ubuntu, install the development packages with `sudo apt install build-essential cmake libglfw3-dev libgl-dev libglm-dev`.

## Nix on Linux

Run `nix develop` from the repository root to get the C++ toolchain, CMake, GLFW, GLM, OpenGL development files, Asciidoctor PDF, CodeRay and a JDK. The flake pins Nixpkgs for x86-64 and ARM64 Linux. With flakes disabled, `nix-shell` uses your local Nixpkgs.

You can also build both examples and the PDF directly with the flake.

```sh
nix build
./result/bin/triangle-raii
nix build .#paper -o result-paper
```

The paper build writes `result-paper/opengl.pdf`. It uses Asciidoctor PDF directly and needs no Maven downloads.

## From the first triangle to RAII

Start with [the single-file example](example/main.cpp) to follow the paper. Then compare its render loop with [the object-oriented version](example/raii/main.cpp). Both programs accept `--rectangle`. Hold Space for wireframe or press Escape to quit.

```sh
./build/triangle-raii
./build/triangle-raii --rectangle
./build/triangle-raii --texture
```

Hold **B** in any of these modes to halve the RGB values. In `--texture` mode, hold **F** to switch from nearest to linear filtering. Release either key to restore the default. The checkerboard uses four texels defined in C++, so it needs no image files.

In the three modes above, hold **S** to scale the shape to half size, **R** to rotate it 90 degrees anticlockwise and **T** to move it 0.25 units to the right. Combine the keys in any order. [Transform](example/raii/transform.hpp) uses GLM to apply scaling first, rotation second and translation last. Release the keys to reset the shape.

In [example/raii](example/raii), each object acquires its resources in its constructor and releases them in its destructor. This is called Resource Acquisition Is Initialization (RAII).

- [Glfw and Window](example/raii/window.cpp) manage GLFW, the window and its OpenGL context.
- [ShaderProgram](example/raii/shader_program.cpp) compiles and links the [GLSL sources](example/raii/shaders.hpp).
- [Mesh](example/raii/mesh.cpp) owns the VAO, VBO and optional EBO. Each vertex stores a 3D position, a colour and two texture coordinates.
- [Texture2D](example/raii/texture.cpp) uploads the checkerboard, sets wrapping and filtering, and releases the texture when it goes out of scope.

C++ destroys local objects in reverse order. In `run()`, the mesh and shader program release their resources while the window's context is still active, even if an exception interrupts the example.

## Build the paper

The guide includes code directly from the C++ files. To refresh the checked-in PDF from the repository root, run the following in `nix develop` or with Asciidoctor PDF and CodeRay installed.

```sh
asciidoctor-pdf -a reproducible -o opengl-preview.pdf paper/src/main/asciidoc/opengl.adoc
```

With a JDK and access to Maven Central, run `./mvnw` inside `paper/`. The Maven build writes `paper/target/asciidoc/pdf/opengl.pdf`.
