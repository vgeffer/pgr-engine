#pragma once 
#include "Core/Rendering/RenderGraph/Private/Types.hpp"
#include <vector>
#include <glm/glm.hpp>

#include <Common/Common.hpp>
#include <Core/Rendering/RenderGraph/Types.hpp>
#include <Core/Rendering/RenderGraph/Private/Fwd.hpp>

namespace pgr::Core::Rendering::RenderGraph::Private {

    class PassBase {
        public:
            virtual ~PassBase();

            virtual u32 PassInputCount() const;
            virtual std::vector<Private::AttachmentUsage*> PassInputs() const;
            virtual std::vector<Private::AttachmentUsage*> PassOutputs() const;

            inline u8 Mark() const noexcept { return mMark; }
            inline u8 Mark(u8 mark) noexcept { return  mMark = mark; }

        protected:
            explicit PassBase(Template* parent, u32 passID, const char* passName);
        
            /* Wrappers around the friends */
            PGR_NODISCARD ImageRef CreateImage(
                vk::Format format, ImageSizeReference sizeRef, 
                float width, float height, u32 depth, u32 mipLevels, 
                u32 arrayLevels, const glm::vec4& clearColor);  /* TODO: Inlining */

            PGR_NODISCARD BufferRef CreateBuffer();

        protected:
            Template* mParent;
            u32 mPassID;
           

        private:
            u8 mMark;    // For graph building   
            PGR_DEBUG_ONLY(const char* mPassName = nullptr;)
        
    };
}
