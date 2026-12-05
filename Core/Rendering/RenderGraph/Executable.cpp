


#include "Executable.hpp"

using namespace pgr::Core::Rendering::RenderGraph;

void Executable::Dispatch(const u32 image) {

    vk::CommandBufferBeginInfo beginInfo = vk::CommandBufferBeginInfo();
    mCommandBuffer.begin(beginInfo);

}