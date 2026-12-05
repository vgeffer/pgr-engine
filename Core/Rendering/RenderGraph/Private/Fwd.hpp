#pragma once 

namespace pgr::Core::Rendering::RenderGraph {

    namespace Private {
        class PassBase;
        class PipelinePassBase;
        struct ImageInfo;
        struct ImageUsage;
        struct BufferInfo;
    }

    class Template;
    class GraphicsPass;
    class ComputePass;
    class TransferPass;


    enum class ImageSizeReference;
    enum class OutputAction;
    enum class BufferMemoryHint;
}
