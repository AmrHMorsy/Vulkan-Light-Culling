#pragma once
#include "Includes.h"

#define LINEAR 0
#define LOGARITHMIC 1

#define GATHER 0
#define MATRIX_SCATTER 1
#define ATOMIC_SCATTER 2

#define _8x8 0
#define _16x16 1
#define _32x32 2

const float PI = 3.14159;
const int NUM_SUPPORTED_TILE_RESOLUTIONS = 3;
const int MAX_NUM_THREADS_PER_WORKGROUP = 1024;
const int MAX_NUM_LIGHTS = 8192;
const int MAX_NUM_MODELS = 1000;
const int MAX_FRAMES_IN_FLIGHT = 3;

const std::array<glm::uvec2, NUM_SUPPORTED_TILE_RESOLUTIONS> tileResolutions{
    glm::uvec2(8, 8),
    glm::uvec2(16, 16),
    glm::uvec2(32, 32)
};

const std::vector<const char *> tileResolutionStrings = {
    "8x8",
    "16x16",
    "32x32"
};

std::unordered_map<std::string, int> workDistributionStrategiesMap{
    {"gather", GATHER},
    {"matrixscatter", MATRIX_SCATTER},
    {"atomicscatter", ATOMIC_SCATTER}
};

std::unordered_map<int, std::string> workDistributionStrategiesNameMap{
    {GATHER, "gather"},
    {MATRIX_SCATTER, "matrixscatter"},
    {ATOMIC_SCATTER, "atomicscatter"}
};

std::unordered_map<std::string, int> tileResolutionsIndicesMap{
    {"8x8", _8x8},
    {"16x16", _16x16},
    {"32x32", _32x32}
};

const uint SHOW_ALBEDO                   = 1u << 0 ;
const uint SHOW_NORMAL                   = 1u << 1 ;
const uint SHOW_DEPTH                    = 1u << 2 ;
const uint SHOW_HEAT_MAP                 = 1u << 3 ;
const uint LIGHT_CULLING                 = 1u << 4 ;
const uint DEPTH_SLICING_LINEAR          = 1u << 6 ;
const uint DEPTH_SLICING_LOGARITHMIC     = 1u << 7 ;
const uint LIGHT_CULLING_25D             = 1u << 8 ;
const uint STOCHASTIC_LIGHT_CULLING      = 1u << 9 ;
