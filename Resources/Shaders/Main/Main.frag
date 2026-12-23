#version 450


const int MAX_NUM_LIGHTS = 8192;
const int MAX_NUM_MODELS = 1000;
const float PI = 3.14159265359;

const uint SHOW_ALBEDO                   = 1u << 0 ;
const uint SHOW_NORMAL                   = 1u << 1 ;
const uint SHOW_DEPTH                    = 1u << 2 ;
const uint SHOW_HEAT_MAP                 = 1u << 3 ;
const uint LIGHT_CULLING                 = 1u << 4 ;
const uint STOCHASTIC_LIGHT_CULLING      = 1u << 9 ;

layout(early_fragment_tests) in;

layout(location = 0) in vec3 vertex;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 textureCoordinates;
layout(location = 3) in flat uint drawID;

layout(location = 0) out vec4 fragment;

layout(set = 0, binding =  1) uniform FragmentShaderUniformVariables{
    uint flags;
    uint numLights;
    float cameraNearPlane;
    float cameraFarPlane;
    uint numCellsPerTile;
    float depthPowerValue;
    uvec2 tileResolution;
    vec2 screenResolution;
    uvec2 numTiles2D;
    vec4 cameraPosition;
    vec4 kd[MAX_NUM_MODELS];
    vec4 lightPositions[MAX_NUM_LIGHTS];
    vec4 lightColors[MAX_NUM_LIGHTS];
    vec4 lightVarianceControlValues[MAX_NUM_LIGHTS];
} fs;

layout(set = 0, binding = 2) readonly buffer TileLightCount {
    uint tileLightCount[];
};

layout(set = 0, binding = 3) readonly buffer TileLightIndices {
    uint tileLightIndices[];
};

layout(set = 0, binding = 4) readonly buffer MaxLightCountBuffer{
    uint globalMaxLightCount;
};

layout(set = 0, binding = 5) uniform sampler2D albedo[MAX_NUM_MODELS];

float ComputeAttenutation(float dist, float lightVarianceControlValue)
{
    float f = 1.0 / (dist * dist);
    
    if((fs.flags & STOCHASTIC_LIGHT_CULLING) != 0u)
        return max(lightVarianceControlValue, f);
    else
        return f;
}

vec3 ComputeRadiance(vec3 normal, vec3 albedo, uint startingIndex, uint endingIndex)
{
    vec3 out_radiance = vec3(0.0);
    for(uint i = startingIndex; i < endingIndex; i++){
        uint lightIndex = tileLightIndices[i];
        vec3 light = normalize(fs.lightPositions[lightIndex].rgb - vertex);
        float dist = length(fs.lightPositions[lightIndex].rgb - vertex);
        float attenuation = ComputeAttenutation(dist, fs.lightVarianceControlValues[lightIndex].r);
        vec3 inRadiance = fs.lightColors[lightIndex].rgb * attenuation;
        float cos_theta = max(dot(normal, light), 0.0);
        out_radiance += albedo * inRadiance * cos_theta ;
    }

    return out_radiance;
}

vec3 ComputeRadiance(vec3 normal, vec3 albedo)
{
    vec3 out_radiance = vec3(0.0);
    for(uint i = 0; i < fs.numLights; i++){
        vec3 light = normalize(fs.lightPositions[i].rgb - vertex);
        float dist = length(fs.lightPositions[i].rgb - vertex);
        float attenuation = 1.0 / (dist * dist);
        vec3 inRadiance = fs.lightColors[i].rgb * attenuation;
        float cos_theta = max(dot(normal, light), 0.0);
        out_radiance += albedo * inRadiance * cos_theta ;
    }

    return out_radiance;
}

vec3 DisplayHeatMap(uint lightCount, uint globalMaxLightCount)
{
    float lightConcentration = 0;
    if(globalMaxLightCount > 0)
       lightConcentration = (log(1+lightCount)) / (log(1+globalMaxLightCount));

    vec3 heat;
    if(lightConcentration < 0.33)
        heat = mix(vec3(0,0,1), vec3(0,1,0), lightConcentration / 0.33);
    else if (lightConcentration < 0.66)
        heat = mix(vec3(0,1,0), vec3(1,1,0), (lightConcentration - 0.33) / 0.33);
    else
        heat = mix(vec3(1,1,0), vec3(1,0,0), (lightConcentration - 0.66) / 0.33);
     
    return heat;
}

void main()
{
    if((fs.flags & SHOW_DEPTH) != 0u){
        float depth = pow(gl_FragCoord.z, fs.depthPowerValue);
        fragment = vec4(vec3(depth), 1.0f);
        return;
    }
    
    if((fs.flags & SHOW_NORMAL) != 0u){
        fragment = vec4(normal, 1.0f);
        return;
    }
    
    vec3 albedo = texture(albedo[drawID], textureCoordinates).rgb;
    if((albedo.r == 0.0f)&&(albedo.g == 0.0f)&&(albedo.b == 0.0f))
        albedo = vec3(fs.kd[drawID]);
    else
        albedo *= vec3(fs.kd[drawID]);
    
    if((fs.flags & SHOW_ALBEDO) != 0u){
        fragment = vec4(albedo, 1.0f);
        return;
    }
    
    vec3 view = normalize(fs.cameraPosition.rgb - vertex);
    uvec2 tileUV = uvec2(gl_FragCoord.xy) / fs.tileResolution;
    uint tileIndex = (tileUV.y * fs.numTiles2D.x) + tileUV.x;
    uint lightCount = tileLightCount[tileIndex];
    
    if((fs.flags & SHOW_HEAT_MAP) != 0u){
        fragment = vec4(DisplayHeatMap(lightCount, globalMaxLightCount), 1.0f);
        return;
    }
    
    if((fs.flags & LIGHT_CULLING) != 0u){
        uint startingIndex = (tileIndex * fs.numLights);
        uint endingIndex = startingIndex + lightCount;
        vec3 color = ComputeRadiance(normal, albedo, startingIndex, endingIndex);
        color = pow(color, vec3(1.0/2.2));
        color = color / (color + vec3(1.0));
        fragment = vec4(color, 1.0f);
        return;
    }
    else{
        vec3 color = ComputeRadiance(normal, albedo);
        color = pow(color, vec3(1.0/2.2));
        color = color / (color + vec3(1.0));
        fragment = vec4(color, 1.0f);
        return;
    }
}
