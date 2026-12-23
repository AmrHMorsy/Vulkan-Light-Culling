#include "UI.h"
#include "Scene.h"
#include "Engine.h"
#include "Events.h"
#include "SwapChain.h"
#include <nlohmann/json.hpp>
#include <fstream>


void ParseJSON(const std::string& filePath, const std::string& assetsFilePath, std::string& sceneName, std::string& sceneBaseFilePath, int& numLights, int& workDistributionStrategy, int& selectedTileResolution);
void Build(ApplicationInfo& application, std::string sceneName, std::string sceneBaseFilePath, int numLights, int workDistributionStrategy, int selectedTileResolution, std::string assetsFilePath, std::string shadersPath);
void Launch(ApplicationInfo& application);
void Destroy(ApplicationInfo& application);



int main(int argc, char* argv[])
{
    std::filesystem::path projectRoot = PROJECT_ROOT;
    std::filesystem::path configPath = projectRoot / "Input.json";
    std::filesystem::path assetsPath = projectRoot / "Resources/assets/";
    std::filesystem::path shadersPath = projectRoot / "Resources/Shaders/";
    std::string configFilePath = configPath.string();
    std::string assetsFilePath = assetsPath.string();
    std::string shadersFilePath = shadersPath.string();
    
    std::string sceneName, sceneBaseFilePath;
    int numLights, workDistributionStrategy, tileResolution;
    ParseJSON(configFilePath, assetsFilePath, sceneName, sceneBaseFilePath, numLights, workDistributionStrategy, tileResolution);
    
    ApplicationInfo application;
    Build(application, sceneName, sceneBaseFilePath, numLights, workDistributionStrategy, tileResolution, assetsFilePath, shadersFilePath);
    Launch(application);
    Destroy(application);
    
    return 0;
}

void ParseJSON(const std::string& filePath, const std::string& assetsFilePath, std::string& sceneName, std::string& sceneBaseFilePath, int& numLights, int& workDistributionStrategy, int& selectedTileResolution)
{
    std::ifstream stream(filePath);
    if(!stream.is_open())
        throw std::runtime_error("Failure to open the JSON file containing input configurations");
    
    nlohmann::json config = nlohmann::json::parse(stream);
    
    if(!config.contains("numLights"))
        throw std::runtime_error("JSON file does not contain scene details");
        
    numLights = config["numLights"];
    
    if(!config.contains("scene"))
        throw std::runtime_error("JSON file does not contain scene details");
    
    if(!config["scene"].contains("name"))
        throw std::runtime_error("JSON file does not contain scene's name");
    
    if(!config["scene"].contains("folderName"))
        throw std::runtime_error("JSON file does not contain scene folder name");

    sceneName = config["scene"]["name"];
    std::string folderName = config["scene"]["folderName"];
    sceneBaseFilePath = assetsFilePath + folderName + "/";
    
    if(!config.contains("LightCullingConfigs"))
        throw std::runtime_error("JSON file does not contain Light Culling Configurations");
    
    if(!config["LightCullingConfigs"].contains("tileResolution"))
        throw std::runtime_error("JSON file does not specify the tile resolution for light culling");
    
    if(!config["LightCullingConfigs"].contains("workDistributionStrategy"))
        throw std::runtime_error("JSON file does not specify the GPU work distribution strategy of light culling");
    
    workDistributionStrategy = workDistributionStrategiesMap[config["LightCullingConfigs"]["workDistributionStrategy"]];
    selectedTileResolution = tileResolutionsIndicesMap[config["LightCullingConfigs"]["tileResolution"]];
}

void Build(ApplicationInfo& application, std::string sceneName, std::string sceneBaseFilePath, int numLights, int workDistributionStrategy, int selectedTileResolution, std::string assetsFilePath, std::string shadersPath)
{
    Engine::Build(application.engine, application.window);
    UI::Build(application.ui, application.engine, application.window, assetsFilePath);
    Scene::Build(application.scene, application.engine, sceneName, sceneBaseFilePath, numLights, workDistributionStrategy, selectedTileResolution, assetsFilePath, shadersPath);
}

void Launch(ApplicationInfo& application)
{
    while(!glfwWindowShouldClose(application.window.handle)){
        glfwPollEvents();
        Events::Handle(application.window.handle, application.scene);
        application.engine.imageIndex = SwapChain::AcquireNextImage(application.engine, application.window, application.frame);
        
        if(application.engine.imageIndex == -1)
            continue;
        
        Scene::Record(application.scene, application.engine, application.frame);
        UI::Record(application.ui, application.scene, application.window, application.engine, application.frame);
        Scene::Submit(application.scene, application.engine, application.frame);
        UI::Submit(application.ui, application.scene, application.window, application.frame, application.engine);
        
        if(!SwapChain::PresentImage(application.engine, application.ui.renderFinishedSemaphores[application.frame]))
            continue;
        
        application.frame = (application.frame + 1) % MAX_FRAMES_IN_FLIGHT;
    }
}

void Destroy(ApplicationInfo& application)
{
    vkDeviceWaitIdle(application.engine.logicalDevice) ;
    glfwSetWindowUserPointer(application.window.handle, nullptr);
    glfwDestroyWindow(application.window.handle);
    vkDestroyDevice(application.engine.logicalDevice, NULL) ;
    vkDestroySurfaceKHR(application.engine.vulkanInstance, application.engine.windowSurface, NULL);
    vkDestroyInstance(application.engine.vulkanInstance, NULL);
    glfwTerminate();
}
