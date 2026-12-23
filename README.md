# Light Culling Demo

A real-time demonstration of GPU-based light culling implemented in C++ and Vulkan, featuring tiled, 2.5D, and stochastic light culling, as well as multiple GPU work distribution strategies.

For a detailed explanation of the techniques implemented in this demo, see my blog post, [Light Culling in Vulkan](https://amrhmorsy.github.io/blog/2026/LightCulling/).

<br>

<p align="center">
  <img src="Results/Bistro.png" width="100%"/>
</p>

<br>

## Features

The demo features an interactive UI that allows the user to:

- Monitor performance metrics such as FPS, triangle count, and frame time.
- Display the albedo, normal, and depth buffers.
- Visualize the light culling heatmap.
- Enable or disable light culling.
- Enable or disable 2.5D light culling.
- Adjust the number of depth cells per tile.
- Switch between linear and logarithmic depth slicing.
- Enable or disable stochastic light culling.
- Adjust stochastic light culling parameters.

<br>

## Configuration

The following parameters are specified in `input.json` and loaded at startup.

| Parameter | Supported Values |
|---|---|
| Scene Format | OBJ (`.obj`) |
| Light Count | Up to 8,192 |
| Tile Size | 8×8, 16×16, 32×32 |
| GPU Work Distribution | Gather, Scatter Matrix, Scatter Atomic |

<br>

> [!NOTE]
> Each scene must reside in a separate folder under `resources/assets/`.
> Specify the corresponding folder name in the JSON configuration file.

<br>

## Building From Source

### Prerequisites

  - CMake 3.21 or later
  - Vulkan SDK
  - vcpkg
  - A C++17-compatible compiler
  - Git

### Build Instructions (macOS)

From the project root, run the following script: 

```bash
./build.sh
```

Launch the demo.

```bash
./Build/LightCullingDemo
```

<br>

## Gallery 

<p align="center">
  <img src="Results/Bistro.png" width="49%"/>
  <img src="Results/Bistro_HeatMap.png" width="49%"/>
</p>

<p align="center">
  <img src="Results/San_Miguel.png" width="49%"/>
  <img src="Results/San_Miguel_HeatMap.png" width="49%"/>
</p>

<p align="center">
  <img src="Results/Sponza.png" width="49%"/>
  <img src="Results/Sponza_HeatMap.png" width="49%"/>
</p>

<p align="center">
  <img src="Results/sibenik.png" width="49%"/>
  <img src="Results/sibenik_HeatMap.png" width="49%"/>
</p>

<br>

## References

1. T. Harada, J. McKee, and J. C. Yang.
   [Forward+: Bringing Deferred Lighting to the Next Level](https://diglib.eg.org/items/1db2c4c6-dcab-42ea-8c0a-6805d781759e).
   Eurographics, 2012.

2. T. Harada.
   *A 2.5D Culling for Forward+*.
   SIGGRAPH Asia Technical Briefs, 2012.

3. T. Akenine-Möller et al.
   *Real-Time Rendering*, 4th Edition.
   Section 20.3, Tiled Shading, 2018.

4. Y. Tokuyoshi and T. Harada.
   [Stochastic Light Culling](https://jcgt.org/published/0005/01/02/).
   Journal of Computer Graphics Techniques, 2016.

5. [Vulkan Specification](https://docs.vulkan.org/spec/latest/index.html).
