#include "Renderer.hpp"
#include "App/Application.hpp"
#include "Core/Presentation/SwapChain.hpp"
#include "vulkan/vulkan.hpp"
#include <Core/Presentation/Window.hpp>
#include <vector>

using namespace pgr::Core::Rendering;

/* Shorthands */
using App = pgr::App::Application;

Renderer::Renderer(const Presentation::Window& target) : mSwapChain(target) {

    /* Create command pool */
    vk::CommandPoolCreateInfo commandPoolInfo = vk::CommandPoolCreateInfo()
        .setFlags(vk::CommandPoolCreateFlagBits::eResetCommandBuffer)
        .setQueueFamilyIndex(::App::UsedDevice().GraphicsQueueFamily());

    mCommandPool = static_cast<vk::Device>(::App::UsedDevice()).createCommandPool(commandPoolInfo);

    /* Allocate the buffers */
    vk::CommandBufferAllocateInfo commandBuffersInfo = vk::CommandBufferAllocateInfo()
        .setCommandBufferCount(kMaxFramesInFlight)
        .setCommandPool(mCommandPool)
        .setLevel(vk::CommandBufferLevel::ePrimary);


    /* Alloc buffers */    
    const auto cmdBuffers = static_cast<vk::Device>(::App::UsedDevice())
        .allocateCommandBuffers(commandBuffersInfo);
    
    for (u32 i = 0; i < kMaxFramesInFlight; i++) {

        /* Allocate synchronization */
        vk::FenceCreateInfo fenceInfo = vk::FenceCreateInfo()
            .setFlags(vk::FenceCreateFlagBits::eSignaled);

        mFrameStuctures[i] = {
            static_cast<vk::Device>(::App::UsedDevice()).createFence(fenceInfo),
            static_cast<vk::Device>(::App::UsedDevice()).createSemaphore(vk::SemaphoreCreateInfo {}),
            cmdBuffers[i]
        };
    }

    /* Submission semaphores are per-image */
    for (u32 i = 0; i < mSwapChain.ImageCount(); i++) {
        mSubmitSemaphores.emplace_back(
            static_cast<vk::Device>(::App::UsedDevice()).createSemaphore(vk::SemaphoreCreateInfo {})
        );
    }
}

void Renderer::Destroy() {
    const auto& device = static_cast<vk::Device>(::App::UsedDevice());
    
    device.destroyCommandPool(mCommandPool);

    for (u32 i = 0; i < kMaxFramesInFlight; i++) {
        device.destroySemaphore(mFrameStuctures[i].imgAcqSemaphore);
        device.destroyFence(mFrameStuctures[i].frameDoneFence);
    }

    for (const auto& semaphore : mSubmitSemaphores) {
        device.destroySemaphore(semaphore);
    }
    
    mSwapChain.Destroy();
}

bool Renderer::RequestFrame() {

    mUsedFrameIdx = (mUsedFrameIdx + 1) % kMaxFramesInFlight;
    auto& [frameDone, imgAcquire, cmdBuffer] = mFrameStuctures[mUsedFrameIdx];
    
    /* Await frame to be freed */    
    auto result = static_cast<vk::Device>(::App::UsedDevice()).waitForFences(1, &frameDone, true, 1ull << 63);
    mUsedImageIdx = mSwapChain.RequestNextImage(imgAcquire);

    return true;
}

void Renderer::Dispatch() {

    auto& [frameDone, imgAcquire, cmdBuffer] = mFrameStuctures[mUsedFrameIdx];

    /* Fence has already been awaited in RequestFrame. Now just reset it in preparation for next drawing */
    auto result = static_cast<vk::Device>(::App::UsedDevice()).resetFences(1, &frameDone); 
    
    /* Record buffers */

   
    /* Submit */
    std::array<vk::Semaphore, 1> waitSemaphores { imgAcquire },
                                 signalSemaphores { mSubmitSemaphores[mUsedImageIdx] };
    std::array<vk::PipelineStageFlags, 1> waitStages { vk::PipelineStageFlagBits::eColorAttachmentOutput };

    vk::SubmitInfo submitInfo = vk::SubmitInfo()
        .setWaitSemaphores(waitSemaphores)
        .setWaitDstStageMask(waitStages)
        .setCommandBufferCount(1)
        .setPCommandBuffers(&cmdBuffer)
        .setSignalSemaphores(signalSemaphores);

    ::App::UsedDevice().GraphicsQueue().submit(submitInfo, frameDone);

    /* Display */
    vk::SwapchainKHR swapchain = mSwapChain;
    vk::PresentInfoKHR presentInfo = vk::PresentInfoKHR()
        .setWaitSemaphores(signalSemaphores)
        .setSwapchainCount(1)
        .setPSwapchains(&swapchain)
        .setPImageIndices(&mUsedImageIdx);

    result = ::App::UsedDevice().PresentQueue().presentKHR(presentInfo);
}



/*

auto result = static_cast<vk::Device>(::App::UsedDevice())
        .waitForFences(1, &mFrameDrawnFence, true, 1ull << 63);

    result = static_cast<vk::Device>(::App::UsedDevice())
        .resetFences(1, &mFrameDrawnFence);

    
    mCommandBuffer.reset();


    vk::ClearValue clearColor = vk::ClearValue()
        .setColor(vk::ClearColorValue()
            .setFloat32(std::array<float, 4> { 1.0f, 0.25f, 0.75f, 1.0f }));

    vk::RenderPassBeginInfo passBeginInfo = vk::RenderPassBeginInfo()
        .setRenderPass(mRenderPass)
        .setFramebuffer(mFrameBuffers[usedFramebuffer])
        .setRenderArea(vk::Rect2D{ vk::Offset2D { 0, 0 }, mSwapChain.FrameBufferSize() })
        .setClearValueCount(1)
        .setPClearValues(&clearColor);

    mCommandBuffer.beginRenderPass(passBeginInfo, vk::SubpassContents::eInline);
    mCommandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, mPipeline);
    mCommandBuffer.draw(3, 1, 0, 0);

    mCommandBuffer.endRenderPass();
    mCommandBuffer.end();

    std::array<vk::Semaphore, 1> waitSemaphores { mSwapChain.ImageRequestSemaphore() },
                                 signalSemaphores { mRenderingDoneSemaphore };
    std::array<vk::PipelineStageFlags, 1> waitStages { vk::PipelineStageFlagBits::eColorAttachmentOutput };

    vk::SubmitInfo submitInfo = vk::SubmitInfo()
        .setWaitSemaphores(waitSemaphores)
        .setWaitDstStageMask(waitStages)
        .setCommandBufferCount(1)
        .setPCommandBuffers(&mCommandBuffer)
        .setSignalSemaphores(signalSemaphores);

    ::App::UsedDevice().GraphicsQueue().submit(submitInfo, mFrameDrawnFence);

    vk::SwapchainKHR swapchain = mSwapChain;
    vk::PresentInfoKHR presentInfo = vk::PresentInfoKHR()
        .setWaitSemaphores(signalSemaphores)
        .setSwapchainCount(1)
        .setPSwapchains(&swapchain)
        .setPImageIndices(&usedFramebuffer);

    result = ::App::UsedDevice().PresentQueue().presentKHR(presentInfo);
*/

    /*
    vk::PipelineVertexInputStateCreateInfo vertexInputInfo = vk::PipelineVertexInputStateCreateInfo()
        .setVertexBindingDescriptions(descriptors)
        .setVertexAttributeDescriptions(attributes);

    /* Why the fuck vulkan? 
    vk::PipelineInputAssemblyStateCreateInfo inputAssembly = vk::PipelineInputAssemblyStateCreateInfo()
        .setTopology(vk::PrimitiveTopology::eTriangleList)
        .setPrimitiveRestartEnable(false);

    vk::Extent2D fbSize = mSwapChain.FrameBufferSize();
    vk::Viewport viewport = vk::Viewport()
        .setX(0).setY(0)
        .setWidth(static_cast<float>(fbSize.width))
        .setHeight(static_cast<float>(fbSize.height))
        .setMinDepth(0.0f).setMaxDepth(1.0f);

    vk::Rect2D scissor = vk::Rect2D()
        .setOffset(vk::Offset2D { 0,  0 })
        .setExtent(fbSize);

    vk::PipelineViewportStateCreateInfo viewportState = vk::PipelineViewportStateCreateInfo()
        .setViewportCount(1).setPViewports(&viewport)
        .setScissorCount(1).setPScissors(&scissor);

    vk::PipelineRasterizationStateCreateInfo rasterizer = vk::PipelineRasterizationStateCreateInfo()
        .setDepthClampEnable(false)
        .setRasterizerDiscardEnable(false)
        .setPolygonMode(vk::PolygonMode::eFill)
        .setLineWidth(1.0f)
        .setCullMode(vk::CullModeFlagBits::eBack)
        .setFrontFace(vk::FrontFace::eClockwise)
        .setDepthBiasEnable(false);

    vk::PipelineMultisampleStateCreateInfo multisampling = vk::PipelineMultisampleStateCreateInfo()
        .setSampleShadingEnable(false)
        .setRasterizationSamples(vk::SampleCountFlagBits::e1);

    vk::PipelineColorBlendAttachmentState colorBlendAttachment = vk::PipelineColorBlendAttachmentState()
        .setColorWriteMask(vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG | vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA)
        .setBlendEnable(false);

    vk::PipelineColorBlendStateCreateInfo colorBlending = vk::PipelineColorBlendStateCreateInfo() /* UUUUGH THIS IS WHY THEY MADE AI!!! 
        .setLogicOpEnable(false)
        .setAttachmentCount(1)
        .setPAttachments(&colorBlendAttachment)
        .setBlendConstants(std::array<float, 4> {0, 0, 0, 0});

    vk::PipelineLayoutCreateInfo pipelineLayoutInfo = vk::PipelineLayoutCreateInfo()
        .setSetLayoutCount(0)
        .setPushConstantRangeCount(0);

    vk::AttachmentDescription colorAttachment = vk::AttachmentDescription()
        .setFormat(mSwapChain.FrameBufferFormat())
        .setSamples(vk::SampleCountFlagBits::e1)
        .setLoadOp(vk::AttachmentLoadOp::eClear)
        .setStoreOp(vk::AttachmentStoreOp::eStore)
        .setStencilLoadOp(vk::AttachmentLoadOp::eDontCare)
        .setStencilStoreOp(vk::AttachmentStoreOp::eDontCare)
        .setInitialLayout(vk::ImageLayout::eUndefined)
        .setFinalLayout(vk::ImageLayout::ePresentSrcKHR);

    vk::AttachmentReference colorAttachmentRef = vk::AttachmentReference()
        .setAttachment(0)
        .setLayout(vk::ImageLayout::eColorAttachmentOptimal);

    vk::SubpassDescription subpass = vk::SubpassDescription()
        .setPipelineBindPoint(vk::PipelineBindPoint::eGraphics)
        .setColorAttachmentCount(1)
        .setPColorAttachments(&colorAttachmentRef);

    vk::SubpassDependency dependency = vk::SubpassDependency()
        .setSrcSubpass(vk::SubpassExternal)
        .setDstSubpass(0)
        .setSrcStageMask(vk::PipelineStageFlagBits::eColorAttachmentOutput)
        .setSrcAccessMask(vk::AccessFlagBits::eNone)
        .setDstStageMask(vk::PipelineStageFlagBits::eColorAttachmentOutput)
        .setDstAccessMask(vk::AccessFlagBits::eColorAttachmentWrite);

    vk::RenderPassCreateInfo renderPassInfo = vk::RenderPassCreateInfo()
        .setAttachmentCount(1)
        .setPAttachments(&colorAttachment)
        .setSubpassCount(1)
        .setPSubpasses(&subpass)
        .setDependencyCount(1)
        .setPDependencies(&dependency);

    mLayout = static_cast<vk::Device>(::App::UsedDevice()).createPipelineLayout(pipelineLayoutInfo);
    mRenderPass = static_cast<vk::Device>(::App::UsedDevice()).createRenderPass(renderPassInfo);


    const auto& pipelines = static_cast<vk::Device>(::App::UsedDevice()).createGraphicsPipeline(nullptr, pipelineInfo);
    mPipeline = pipelines.value;


    /* Framebuffers 
    for (const auto& image : mSwapChain.SwapChainImages()) {

        std::cout << image << std::endl;

        std::array<vk::ImageView, 1> attachments { image };

        vk::FramebufferCreateInfo framebufferInfo = vk::FramebufferCreateInfo()
            .setRenderPass(mRenderPass)
            .setAttachments(attachments)
            .setWidth(fbSize.width)
            .setHeight(fbSize.height)
            .setLayers(1);

        vk::Framebuffer fb = static_cast<vk::Device>(::App::UsedDevice()).createFramebuffer(framebufferInfo);
        mFrameBuffers.emplace_back(fb);
    }

    vk::CommandPoolCreateInfo commandPoolInfo = vk::CommandPoolCreateInfo()
        .setFlags(vk::CommandPoolCreateFlagBits::eResetCommandBuffer)
        .setQueueFamilyIndex(::App::UsedDevice().GraphicsQueueFamily());

    mCommandPool = static_cast<vk::Device>(::App::UsedDevice()).createCommandPool(commandPoolInfo);

    vk::CommandBufferAllocateInfo commandBufferInfo = vk::CommandBufferAllocateInfo()
        .setCommandBufferCount(1)
        .setCommandPool(mCommandPool)
        .setLevel(vk::CommandBufferLevel::ePrimary);

    const auto& commandBuffers = static_cast<vk::Device>(::App::UsedDevice()).allocateCommandBuffers(commandBufferInfo);
    mCommandBuffer = commandBuffers[0];

    vk::FenceCreateInfo fenceInfo = vk::FenceCreateInfo()
        .setFlags(vk::FenceCreateFlagBits::eSignaled);
    mFrameDrawnFence = static_cast<vk::Device>(::App::UsedDevice()).createFence(fenceInfo);
    mRenderingDoneSemaphore = static_cast<vk::Device>(::App::UsedDevice()).createSemaphore(vk::SemaphoreCreateInfo {}); */
 
