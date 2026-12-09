#pragma once
#include "Core/Memory/GpuMemory.hpp"
#include "Core/Presentation/Window.hpp"

#include <cstddef>
#include <optional>
#include <vulkan/vulkan.hpp>
#include <Common/Common.hpp>

namespace pgr::Core::Rendering {

    struct GPU final { 
        vk::PhysicalDevice DeviceHandle;
        std::optional<uint32_t> GraphicsQueueFamily,
                                PresentQueueFamily,
                                TransferQueueFamily;
                            
        uint32_t Score;
    
        inline bool IsComplete() const noexcept { return DeviceHandle && GraphicsQueueFamily.has_value() && PresentQueueFamily.has_value(); }
    };

    class Device final {

        public:
            Device() = default;
            Device(std::nullptr_t) {}

            static std::vector<GPU> EnumerateAvailable(const vk::Instance& instance, const Presentation::Window& window); 
            static inline Device Select(const vk::Instance& instance, const GPU& device) { return Device(instance, device); }
            
            inline void WaitToFinish() const { mDevice.waitIdle(); }

            bool SupportsPresentation(const Presentation::Window& window) const;
            void Destroy();

            inline operator vk::Device() const noexcept { return mDevice; }
            inline explicit operator vk::PhysicalDevice() const noexcept { return mPhysDevice; } 

            PGR_NODISCARD inline u32 GraphicsQueueFamily() const noexcept { return mGraphicsQueueFamily; }
            PGR_NODISCARD inline u32 PresentQueueFamily()  const noexcept { return mPresentQueueFamily; }            

            PGR_NODISCARD const inline vk::Queue& GraphicsQueue() const noexcept { return mGraphicsQueue; }
            PGR_NODISCARD const inline vk::Queue& PresentQueue()  const noexcept { return mPresentQueue; }            

        private:
            Device(const vk::Instance& instance, const GPU& deice);

        private:
            Memory::GpuMemory  mDeviceAllocator = nullptr;
            vk::PhysicalDevice mPhysDevice      = nullptr;
            vk::Device         mDevice          = nullptr;

            u32 mGraphicsQueueFamily;
            u32 mPresentQueueFamily;
            u32 mTransferQueueFamily;

            vk::Queue mGraphicsQueue = nullptr;
            vk::Queue mPresentQueue  = nullptr;
            vk::Queue mTransferQueue  = nullptr;
            /* available swapchain details */
    };
}

