#pragma once
#include "vulkan/vulkan.hpp"
#include <vk_mem_alloc.hpp>

namespace pgr::Core::Memory {
    class GpuMemory {
        
        public:
            GpuMemory() = default;
            GpuMemory(std::nullptr_t) {}

            GpuMemory(const GpuMemory&) = delete;
            GpuMemory(GpuMemory&&) = delete;

            GpuMemory(const vk::Instance& instance, const vk::Device& device, const vk::PhysicalDevice physDevice);
            ~GpuMemory();
            

            GpuMemory& operator=(const GpuMemory& other) = delete;
            GpuMemory& operator=(GpuMemory&& other) noexcept;

            void Allocate();


        public:
            vma::Allocator mAllocator = nullptr;
    };
}