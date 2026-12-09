#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>
#include <exception>
#include <iostream>
#include <chrono>

#include <GLFW/glfw3.h>
#include <vulkan/vulkan.hpp>
#include <Common/Common.hpp>
#include <Core/Presentation/Window.hpp>

#include "Application.hpp"
#include "Common/Exceptions.hpp"
#include "Core/Debug/VulkanValidation.hpp"
#include "Core/Rendering/Device.hpp"
#include "Core/Rendering/Renderer.hpp"

using namespace pgr::App;
using namespace std::chrono;

Application::Application(const AppManifest& manifest) {

    if (self != nullptr) /* Only one app object per process */
        throw Common::Exceptions::InstanceExistsError("Another app instance is already running!");

    /* Initialize GLFW */
    if (!glfwInit())
        throw std::runtime_error("GLFW context initialization failed!");

    try {
        bool validationsAvailable = Debug::VulkanValidation::IsAvailable();
        if (!validationsAvailable) 
            std::cerr << "[WARN] Vulkan validations not available, disabling!" << std::endl;

        /* Extensions - autoregister window */
        std::vector<const char*> usedExtensions = Core::Presentation::Window::RequiredVkExtensions(),
                                 usedLayers;

        /* Copy debug extensions */
        if (manifest.Properties & AppManifest::PropertyBits::eUseValidations && validationsAvailable) {
            for (const auto& ext : Debug::VulkanValidation::RequiredVulkanExtensions) usedExtensions.push_back(ext);
            for (const auto& layer : Debug::VulkanValidation::RequiredVulkanLayers) usedLayers.push_back(layer);
        }

        /* Setup vulkan instance */
        vk::ApplicationInfo appInfo = vk::ApplicationInfo()
            .setPApplicationName(manifest.Name)
            .setApplicationVersion(VK_MAKE_VERSION(manifest.Version.Major, manifest.Version.Minor, manifest.Version.Patch))
            .setPEngineName(Common::EngineName)
            .setEngineVersion(VK_MAKE_VERSION(Common::EngineVersionMajor, Common::EngineVersionMinor, Common::EngineVersionPatch))
            .setApiVersion(VK_API_VERSION_1_4);
           
        vk::InstanceCreateInfo instanceInfo = vk::InstanceCreateInfo()
            .setPApplicationInfo(&appInfo)
            .setPEnabledExtensionNames(usedExtensions)
            .setPEnabledLayerNames(usedLayers);

        mVkInstance = vk::createInstance(instanceInfo);
        if (manifest.Properties & AppManifest::PropertyBits::eUseValidations && validationsAvailable) mValidations.Init(mVkInstance);
        
    } catch (std::exception& e) {

        /* Early exit due to app initialization errors */
        std::cerr << "[FATAL ERROR]: " << e.what() << std::endl;

        if (mVkInstance)
            mVkInstance.destroy();

        exit(1);
    }

    self = this;
}

Application::~Application() { 
    
    mValidations.Destroy(mVkInstance);
    mVkInstance.destroy();
    glfwTerminate();

    self = nullptr; 
}

Application::Status Application::Start() {
    

    Application::Status ret = eOk;

    Core::Presentation::Window window = Core::Presentation::Window(mVkInstance, "Title", InitialVideoMode());
    
    /* Select device */
    const auto devices = Core::Rendering::Device::EnumerateAvailable(mVkInstance, window);
    if (devices.empty()) { 
        window.Destroy(mVkInstance); 
        throw Common::Exceptions::VulkanUnavailableError("No vulkan devices available");
    }

    int devID = SelectDevice(devices);
    if (devID < 0 || devID >= devices.size()) {
        window.Destroy(mVkInstance);
        throw Common::Exceptions::NotFoundError("Device index " + std::to_string(devID) + "out of range!");
    }

    try { mUsedDevice = Core::Rendering::Device::Select(mVkInstance, devices[devID]); }
    catch(std::runtime_error& e) {
        window.Destroy(mVkInstance);
        throw e; /* Rethrow any error that occurred */
    }

    /* Device and window are fully valid here */

    while (true) {
        /* Setup timekeeping */
        system_clock::time_point tpPrev = system_clock::now();
        window.Present();

        Core::Rendering::Renderer renderer = Core::Rendering::Renderer(window);

        try {
 
            /* Mainloop */
            while (!window.IsClosing()) {
                
                /* 1. Calculate time elapsed since the last frame */
                system_clock::time_point tpNow = system_clock::now();
                float elapsed = duration_cast<milliseconds>(tpNow - tpPrev).count() / 1000.0f;
                tpPrev = tpNow;
                mGlobalClock += elapsed;

                /* 1. Try to acquire FrameBuffer to be rendered to */ 
                renderer.RequestFrame();

                /* 2. Poll for OS events */
                glfwPollEvents();

                /* 3. Update everything */
                
                /* 4. Dispatch frame to be rendered */
                renderer.Dispatch();
            }
        } 
        catch (Common::Exceptions::WindowReloadMessage) { 

            /* Try preparing new window */
            /* if new window is not compatible with the old device, notify the app and issue APP_RELOAD */

            if (mUsedDevice.SupportsPresentation(window)) { /* destroy old window */ continue; }
            ret = eAppReload;
        }
        catch (Common::Exceptions::AppReloadMesage) { ret = eAppReload; /* Go through usual cleanup */ }
        catch (const std::runtime_error& e)         { std::cerr << e.what() << std::endl; ret = eError; }
        /* Do not catch std::logic_errors, those should crash the app directly */

        /* Cleanup */
        mUsedDevice.WaitToFinish();     // Wait until rendering is done - device should not be busy but just to be safe
    
        //mAssetLoader.invalidate();      // Clean up all assets
        renderer.Destroy();
        window.Destroy(mVkInstance);
        
        mUsedDevice.Destroy();
        return ret;
    }
}

/* By default always select first one */
int Application::SelectDevice(const std::vector<Core::Rendering::GPU>& devices) noexcept { 

    return 0; 
} 


pgr::Core::Presentation::VideoMode Application::InitialVideoMode() noexcept {

    return Core::Presentation::VideoMode()
        .setMode(Core::Presentation::VideoMode::WindowMode::eWindowed)
        .setWidth(800)
        .setWidth(600);
}