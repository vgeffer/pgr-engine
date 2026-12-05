#include "TaskBase.hpp"
#include "Core/Rendering/RenderGraph/Types.hpp"
#include <Core/Rendering/RenderGraph/Template.hpp>

using namespace pgr::Core::Rendering::RenderGraph;
using namespace pgr::Core::Rendering::RenderGraph::Private;

#if defined(_NDEBUG)
PassBase::PassBase(Template* parent, u32 passID, const char* passName)
    : mParent(parent), mPassID(passID) {}
#else
PassBase::PassBase(Template* parent, u32 passID, const char* passName)
    : mParent(parent), mPassID(passID), mPassName(passName) {}
#endif

ImageRef PassBase::CreateImage(vk::Format format, ImageSizeReference sizeRef, 
                               float width, float height, u32 depth, u32 mipLevels, 
                               u32 arrayLevels, const glm::vec4& clearColor) {
    return mParent->CreateImage(format, sizeRef, width, height, depth, mipLevels, arrayLevels, clearColor);
}

