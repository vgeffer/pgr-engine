#pragma once 


#include "Core/Rendering/RenderGraph/Private/Fwd.hpp"
#include "vk_mem_alloc.hpp"
#include "vk_mem_alloc_enums.hpp"
#include "vulkan/vulkan.hpp"

#include <Common/Common.hpp>

namespace pgr::Core::Rendering::RenderGraph {

    enum class ImageSizeReference { eSwapChainRelative, eAbsolute };
    enum class OutputAction       { eClear, eDontCare };
    enum class OperationHint      { eRead, eWrite };


    enum class BufferMemoryHint { eDevice = (u32)vma::MemoryUsage::eGpuOnly, 
                                  ePreferDevice = (u32)vma::MemoryUsage::eAutoPreferDevice, 
                                  ePreferHost = (u32)vma::MemoryUsage::eAutoPreferHost, 
                                  eHost = (u32)vma::MemoryUsage::eCpuOnly, 
                                  eDontCare = (u32)vma::MemoryUsage::eAuto };

    typedef vk::Image(*ExtImageReceiver)(u32);
                
    typedef Private::ImageInfo*  ImageRef;
    typedef Private::BufferInfo* BufferRef;
}