#pragma once
#include <Common/Common.hpp>
#include <vector>
#include "Core/Presentation/SwapChain.hpp"
#include "Core/Rendering/RenderGraph/Executable.hpp"
#include "Core/Rendering/RenderGraph/Tasks.hpp"
#include "Core/Rendering/RenderGraph/Types.hpp"



namespace pgr::Core::Rendering::RenderGraph {

    class Template {

        public:
            inline const static ImageRef SwapChainImage = reinterpret_cast<ImageRef>(-1);

        public:
            Template();
            ~Template();

            PGR_NODISCARD GraphicsPass* CreateGraphicsPass(const char* passName);
            PGR_NODISCARD ComputePass*  CreateComputePass(const char* passName);

            PGR_NODISCARD ImageRef  UseExternalImage(ExtImageReceiver receiver);
            PGR_NODISCARD BufferRef UseExternalBuffer();
            

            PGR_NODISCARD Executable Compile(const Presentation::SwapChain& swapChain) const;

        private:
            PGR_NODISCARD ImageRef  CreateImage(vk::Format format, ImageSizeReference sizeRef, 
                                                float width, float height = 1.0f, u32 depth = 1, 
                                                u32 mipLevels = 1, u32 arrayLevels = 1, 
                                                const glm::vec4& clearColor = glm::vec4(0.0f));
            PGR_NODISCARD BufferRef CreateBuffer(size_t size, BufferMemoryHint hint);

            
            friend class Private::PassBase;
        
        private:
            std::vector<Private::PassBase*> mTasks;
            std::vector<ImageRef> mImages;
            std::vector<BufferRef> mBuffers;
    };
}

