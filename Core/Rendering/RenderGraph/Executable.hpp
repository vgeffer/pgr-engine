#pragma once 

#include <vector>
#include "Core/Presentation/SwapChain.hpp"
#include "Core/Rendering/RenderGraph/Private/Fwd.hpp"
#include "Core/Rendering/RenderGraph/Types.hpp"

namespace pgr::Core::Rendering::RenderGraph {

    class Executable {

        public:

            void dump(); /* Debug only */
            void Dispatch(const u32 image /* Command buffer to record */);

        private:
            

            friend class Template;
    };  
}