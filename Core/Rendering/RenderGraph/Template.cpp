#include "Template.hpp"
#include "Core/Presentation/SwapChain.hpp"
#include "Core/Rendering/RenderGraph/Executable.hpp"
#include "Core/Rendering/RenderGraph/Private/TaskBase.hpp"
#include "Core/Rendering/RenderGraph/Tasks.hpp"
#include "Core/Rendering/RenderGraph/Types.hpp"
#include "vulkan/vulkan.hpp"
#include <Core/Rendering/RenderGraph/Private/Types.hpp>
#include <vector>

using namespace pgr::Core::Rendering::RenderGraph;

GraphicsPass* Template::CreateGraphicsPass(const char* passName) {

    GraphicsPass* pass = new GraphicsPass(this, mTasks.size(), passName); /* ID is the position at which the next pass would be placed */
    GraphicsPass* passRef = dynamic_cast<GraphicsPass*>(mTasks.emplace_back(pass));

    return passRef;
}

ComputePass* Template::CreateComputePass(const char* passName) {

    ComputePass* pass = new ComputePass(this, mTasks.size(), passName);
    ComputePass* passRef = dynamic_cast<ComputePass*>(mTasks.emplace_back(pass));
    
    return passRef;
}

ImageRef Template::CreateImage(vk::Format format, ImageSizeReference sizeRef, 
                               float width, float height, u32 depth, u32 mipLevels, 
                               u32 arrayLevels, const glm::vec4& clearColor) {
    
    Private::ImageInfo* info = new Private::ImageInfo();
        info->format = format;
        info->width = width;
        info->height = height;
        info->depth = depth;
        info->sizeRef = sizeRef;
        info->mipLevels = mipLevels;
        info->arrayLevels = arrayLevels;
        info->clearColor = clearColor;
    
    return mImages.emplace_back(info);
}

BufferRef Template::CreateBuffer(size_t size, BufferMemoryHint hint) {

    Private::BufferInfo* info = new Private::BufferInfo();

    return mBuffers.emplace_back(info);
}
                