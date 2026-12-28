# A Starter's Guide to OpenGL

[Illustrated PDF](opengl-preview.pdf) · [AsciiDoc source](paper/src/main/asciidoc/opengl.adoc)

## Chapter 2 – Vertex buffers and the VAO

From the repository root, build and run this chapter on Linux.

```sh
cmake -S example -B build
cmake --build build
./build/triangle --rectangle
```

Hold Space to see the shared edge. Press Escape to quit.

## Chapter checkpoints

Each commit includes the guide, PDF and programs up to that chapter. To revisit the first chapter, run `git switch --detach chapter-1` and repeat the build commands in its README. Use `git switch main` to return to the complete guide.

| Tag | Chapter | Run after building | Try it |
| --- | --- | --- | --- |
| `chapter-1` | [Introduction](paper/src/main/asciidoc/chapters/01-introduction.adoc) | `./build/triangle` | Hold Space for wireframe. |
| `chapter-2` | [Vertex buffers and the VAO](paper/src/main/asciidoc/chapters/02-buffers.adoc) | `./build/triangle --rectangle` | Hold Space to see the shared edge. |

## Dependencies

Use a Linux desktop with OpenGL 3.3 core support, CMake 3.16+, a C++17 compiler and GLFW 3.3+.
The example uses Linux OpenGL headers and direct linking. On Debian or Ubuntu, install the development packages with `sudo apt install build-essential cmake libglfw3-dev libgl-dev`.

## Nix on Linux

Run `nix develop` from the repository root to get the C++ toolchain, CMake, GLFW, OpenGL development files, Asciidoctor PDF, CodeRay and a JDK. The flake pins Nixpkgs for x86-64 and ARM64 Linux. With flakes disabled, `nix-shell` uses your local Nixpkgs.

You can also build the example and the PDF directly with the flake.

```sh
nix build
./result/bin/triangle --rectangle
nix build .#paper -o result-paper
```

The paper build writes `result-paper/opengl.pdf`. It uses Asciidoctor PDF directly and needs no Maven downloads.

## Build the paper

The guide includes code directly from the C++ files. To refresh the checked-in PDF from the repository root, run the following in `nix develop` or with Asciidoctor PDF and CodeRay installed.

```sh
asciidoctor-pdf -a reproducible -o opengl-preview.pdf paper/src/main/asciidoc/opengl.adoc
```

With a JDK and access to Maven Central, run `./mvnw` inside `paper/`. The Maven build writes `paper/target/asciidoc/pdf/opengl.pdf`.
