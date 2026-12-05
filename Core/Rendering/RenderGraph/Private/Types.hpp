#pragma once 

#include <glm/glm.hpp>
#include "Core/Rendering/RenderGraph/Types.hpp"
#include "vulkan/vulkan.hpp"


#include <Common/Common.hpp>
#include <Core/Rendering/RenderGraph/Private/Fwd.hpp>

namespace pgr::Core::Rendering::RenderGraph::Private {

        enum class AttachmentType { eBuffer, eImage };
        enum class ResourceType   { eInternal, eExternal };
        

        enum PassResourceUsage : u8  { 
            /* Individual bits*/
            eInput = 1 << 0, eOutput = 1 << 1, 
            eColor = 1 << 2, eDepthStencil = 1 << 3, 
            eSrc = 1 << 4,
                                
            /* Pre-build helpers */
            eColorAttachment = eColor | eOutput,
            eDepthAttachment = eDepthStencil | eOutput
        };

        struct alignas(64) ImageInfo {

            vk::Format format;

            float width, height;
            ImageSizeReference sizeRef;

            u32 depth, mipLevels, arrayLevels;
            glm::vec4 clearColor;

            ExtImageReceiver receiver;
        };

        struct BufferInfo {
            
        };

        struct AttachmentUsage {
            AttachmentType type;
            u8 usage;
        };

        struct ImageUsage : AttachmentUsage {
            ImageInfo* image;
        };
}
