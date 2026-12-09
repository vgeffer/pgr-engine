///
/// @file renderer.hpp
/// @author geffevil
///
#pragma once

#include "vulkan/vulkan.hpp"
#include <Core/Rendering/Device.hpp>
#include <Core/Presentation/SwapChain.hpp>
#include <Core/Presentation/Window.hpp>
#include <array>
#include <vector>

namespace pgr::Core::Rendering {

    /* This is temporary struct - to be removed when proper way is written */
    struct alignas(32) FrameData {
        vk::Fence frameDoneFence;
        vk::Semaphore imgAcqSemaphore;
        vk::CommandBuffer cmdBuff;
    };

    /* Device shall outlive this object - TODO: Should make base class system to signify this */
    class Renderer {
        public:
            static constexpr u32 kMaxFramesInFlight = 2;

        public:
          
            Renderer() = default;
            Renderer(const Presentation::Window& target);
            ~Renderer() = default;
            
            bool RequestFrame();
            void Dispatch();
            
            void Destroy();

        private:

            std::array<FrameData, kMaxFramesInFlight> mFrameStuctures;
            std::vector<vk::Semaphore> mSubmitSemaphores;
        
            u32 mUsedFrameIdx = 0;
            u32 mUsedImageIdx = 0;

            Presentation::SwapChain mSwapChain;
            vk::CommandPool mCommandPool;         
    };
}
