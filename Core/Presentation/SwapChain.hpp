#pragma once

#include "Common/Common.hpp"
#include "Core/Presentation/Window.hpp"
#include "vulkan/vulkan.hpp"
#include <vector>
#include <vulkan/vulkan.hpp>
#include <Core/Rendering/Device.hpp>

namespace pgr::Core::Presentation {

    class alignas(32) SwapChain {
        public:
            static bool IsSupportedByDevice(const Rendering::GPU& device);

            SwapChain() = default;
            SwapChain(const Window& window);

            PGR_NODISCARD const inline vk::Extent2D& FrameBufferSize() const noexcept { return mImageSize; }
            PGR_NODISCARD const inline vk::Format& FrameBufferFormat() const noexcept { return mImageFormat; }

            PGR_NODISCARD const inline std::vector<vk::ImageView>& SwapChainImages() const noexcept { return mSwapChainImageViews; }

            //PGR_NODISCARD const inline vk::Semaphore& ImageRequestSemaphore() const noexcept { return mRequestImageSemaphore; }

            PGR_NODISCARD inline operator vk::SwapchainKHR() const noexcept { return mVkSwapChain; }

            PGR_NODISCARD inline u32 ImageCount() const { return mSwapChainImageViews.size(); }
            u32 RequestNextImage(const vk::Semaphore& imgAcqSemaphore);

            void Rebuild();
            void Destroy();

        private:
            
            vk::SwapchainKHR mVkSwapChain = nullptr;  
            std::vector<vk::Image> mSwapChainImages;  
            std::vector<vk::ImageView> mSwapChainImageViews;
            std::vector<vk::Semaphore> mSwapChainSemaphores;

            vk::Extent2D  mImageSize;
            vk::Format    mImageFormat;
    };
}
