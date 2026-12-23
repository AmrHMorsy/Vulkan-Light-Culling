set -e

cmake -S . -B build \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"

cmake --build build --config Release --parallel

SHADERS="Resources/Shaders"

glslc $SHADERS/Main/Main.vert -o $SHADERS/Main/vert.spv

glslc $SHADERS/Main/Main.frag -o $SHADERS/Main/frag.spv

glslc $SHADERS/LightCullingAtomicScatter/LightCullingAtomicScatter.comp -o $SHADERS/LightCullingAtomicScatter/LightCullingAtomicScatter.spv

glslc $SHADERS/LightCullingAtomicScatter/LightCullingAtomicScatterPrepass.comp -o $SHADERS/LightCullingAtomicScatter/LightCullingAtomicScatterPrepass.spv


glslc $SHADERS/LightCullingMatrixScatter/LightCullingMatrixScatter.comp -o $SHADERS/LightCullingMatrixScatter/LightCullingMatrixScatter.spv

glslc $SHADERS/LightCullingMatrixScatter/LightCullingMatrixScatterPrepass.comp -o $SHADERS/LightCullingMatrixScatter/LightCullingMatrixScatterPrepass.spv

glslc $SHADERS/LightCullingMatrixScatter/LightCullingMatrixScatterPostPass.comp -o $SHADERS/LightCullingMatrixScatter/LightCullingMatrixScatterPostPass.spv

glslc $SHADERS/LightCullingGather/LightCullingGather.comp -o $SHADERS/LightCullingGather/LightCullingGather.spv

glslc $SHADERS/DepthPrepass/DepthPrepass.vert -o $SHADERS/DepthPrepass/DepthPrepass_vs.spv

echo "Build completed successfully."
