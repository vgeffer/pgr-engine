#pragma once
#include "Common/Common.hpp"
#include "Core/Rendering/RenderGraph/Private/Types.hpp"
#include "Core/Rendering/RenderGraph/Template.hpp"
#include <Core/Rendering/RenderGraph/Types.hpp>
#include <Core/Rendering/RenderGraph/Private/TaskBase.hpp>
#include <vector>

namespace pgr::Core::Rendering::RenderGraph {

    class GraphicsPass : public Private::PassBase {
        public:
            GraphicsPass(Template* parent, u32 passID, const char* passName) 
                : Private::PassBase(parent, passID, passName) {}

            ImageRef ImageInput(ImageRef ref);

            ImageRef ColorAttachment(OutputAction action, ImageRef ref);
            PGR_NODISCARD ImageRef ColorAttachment(
                OutputAction action, vk::Format format, ImageSizeReference sizeRef, 
                float width = 1.0f, float height = 1.0f, u32 depth = 1, 
                u32 mipLevels = 1, u32 arrayLevels = 1, 
                const glm::vec4& clearColor = glm::vec4(0.0f));

            ImageRef DepthAttachment(OutputAction action, ImageRef ref, bool readOnly = false);
            PGR_NODISCARD ImageRef DepthAttachment(
                OutputAction action, vk::Format format, ImageSizeReference sizeRef, 
                float width = 1.0f, float height = 1.0f, u32 depth = 1, 
                u32 mipLevels = 1, u32 arrayLevels = 1, 
                float depthClean = 0.0f, u8 stencilClean = 0);

            BufferRef BufferInput(BufferRef ref);
            BufferRef BufferOutput(OutputAction action);
            PGR_NODISCARD BufferRef BufferOutput(OutputAction action, vk::DeviceSize size, BufferMemoryHint hint);

        private:
            std::vector<Private::ImageUsage> mImageUsages;
    };


    class ComputePass : public Private::PassBase {
        public:
            ComputePass(Template* parent, u32 passID, const char* passName) 
                : Private::PassBase(parent, passID, passName) {}

            ImageRef ImageInput(ImageRef ref);

            ImageRef ImageOutput(OutputAction action, ImageRef ref);
            PGR_NODISCARD ImageRef ImageOutput(
                OutputAction action, vk::Format format, ImageSizeReference sizeRef, 
                float width = 1.0f, float height = 1.0f, u32 depth = 1, 
                u32 mipLevels = 1, u32 arrayLevels = 1, 
                const glm::vec4& clearColor = glm::vec4(0.0f));
    };


    class TransferPass : public Private::PassBase {
        public:
            TransferPass(Template* parent, u32 passID, const char* passName) 
                : Private::PassBase(parent, passID, passName) {}
    };
}
