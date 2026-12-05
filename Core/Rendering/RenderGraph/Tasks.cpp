#include "Tasks.hpp"
#include "Common/Exceptions.hpp"
#include "glm/fwd.hpp"
#include "vulkan/vulkan.hpp"
#include <Core/Rendering/RenderGraph/Types.hpp>
#include <Core/Rendering/RenderGraph/Template.hpp>
#include "Core/Rendering/RenderGraph/Private/Types.hpp"

using namespace pgr::Core::Rendering::RenderGraph;


ImageRef GraphicsPass::ColorAttachment(OutputAction action, ImageRef ref) {

    /* Look if image was already attached on the input */
    for (auto& image : mImageUsages) {

        if (ref == image.image) {

            if (image.usage & Private::eSrc)
                throw Common::Exceptions::AlreadyInUseError("Trying to attach image that is sourced by the same pass");

            if (image.usage & Private::eOutput)
                throw Common::Exceptions::AlreadyInUseError("This pass already writes to the same pass");

            if (image.usage & Private::eDepthStencil)
                throw Common::Exceptions::InvalidUsageError("Unable to write color data to Depth/Stencil attachment!");
            
            image.usage |= Private::eColorAttachment;
            return ref; /* Image already attached, perform edits*/
        } 
    }

    mImageUsages.emplace_back(Private::ImageUsage { Private::AttachmentType::eImage, Private::eColorAttachment, ref });
    return ref;
}

ImageRef GraphicsPass::DepthAttachment(OutputAction action, ImageRef ref, bool readOnly) {

    /* Look if there is another depth/stencil in use */
    for (auto& image : mImageUsages) {

        if (image.usage & Private::eDepthStencil)
            throw Common::Exceptions::AlreadyInUseError("Only one dept/stencil attachment can be used per-pass");
    }

    /* Try to find the image and update it */
    for (auto& image : mImageUsages) {

        if (ref == image.image) {

            if (image.usage & Private::eColor)
                throw Common::Exceptions::InvalidUsageError("Unable to write color data to Depth/Stencil attachment!");
            
            image.usage |= Private::eDepthStencil;
            image.usage |= readOnly ? 0 : Private::eOutput;
        
            return ref; /* Image already attached, perform edits*/
        } 
    }

    mImageUsages.emplace_back(Private::ImageUsage { Private::AttachmentType::eImage, Private::eDepthAttachment, ref });
    return ref;
}

ImageRef GraphicsPass::ColorAttachment(
    OutputAction action, vk::Format format, ImageSizeReference sizeRef, float width, 
    float height, u32 depth, u32 mipLevels, u32 arrayLevels, const glm::vec4& clearColor) {

    ImageRef ref = CreateImage(format, sizeRef, width, height, depth, mipLevels, arrayLevels, clearColor);
    mImageUsages.emplace_back(Private::ImageUsage {
        Private::AttachmentType::eImage, Private::eColorAttachment | Private::eSrc, ref
    });

    return ref;
}

ImageRef GraphicsPass::DepthAttachment(
    OutputAction action, vk::Format format, ImageSizeReference sizeRef, float width, 
    float height, u32 depth, u32 mipLevels, u32 arrayLevels, float depthClean, u8 stencilClean) {

    /* Check if deph is already in use - only one depth attachment per */
    for (auto& image : mImageUsages) {
        if (image.usage & Private::eDepthStencil)
            throw Common::Exceptions::AlreadyInUseError("Only one dept/stencil attachment can be used per-pass");
    }

    /* Create image and save usage */
    ImageRef ref = CreateImage(format, sizeRef, width, height, depth, mipLevels, arrayLevels, 
        glm::vec4(depthClean, static_cast<float>(stencilClean), 0, 0));
    mImageUsages.emplace_back(
        Private::ImageUsage { Private::AttachmentType::eImage, Private::eDepthAttachment | Private::eSrc });
    return ref;
}
