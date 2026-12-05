#include "Common/Exceptions.hpp"
#include "Common/Utils/Linq.hpp"
#include "Core/Rendering/RenderGraph/Private/TaskBase.hpp"
#include <algorithm>
#include <vector>

#include <Common/Common.hpp>
#include <Core/Rendering/RenderGraph/Template.hpp>
#include <Core/Rendering/RenderGraph/Executable.hpp>

using namespace pgr::Core::Rendering::RenderGraph;

static std::vector<Private::PassBase*> GetPassesWithInputResource(void* output, const std::vector<Private::PassBase*>& passes) {

    return pgr::Common::Utils::Linq(passes.begin(), passes.end())
        .Where([](Private::PassBase* pass) { return true; } )
        .ToVector();
}

static bool HasOnlyExternalDependencies(const Private::PassBase* pass) {

    const auto& passInputs = pass->PassInputs();
    return pgr::Common::Utils::Linq(passInputs.begin(), passInputs.end())
        .All([](void* input) { return true; });
}

enum GraphMark : u8 { eNo, eSeen, eVisited };

Executable Template::Compile(const Presentation::SwapChain& swapChain) const {

    /* Retrieve and link swapchain */
    const auto& swapSize = swapChain.FrameBufferSize();
    const auto& swapFormat = swapChain.FrameBufferFormat();

    /* Build DAG and get topological ordering */
    std::stack<Private::PassBase*> dfsStack;
    std::vector<Private::PassBase*> order;

    for (const auto pass : mTasks) {

        /* All nodes that do not have any inputs */
        if (pass->PassInputCount() == 0) { 
            pass->Mark(eNo);
            dfsStack.emplace(pass);
        }

        /* All nodes that only have external inputs */
        else if (HasOnlyExternalDependencies(pass)) {
            pass->Mark(eNo);
            dfsStack.emplace(pass);
        }
    }

    /* Do DFS */
    while (!dfsStack.empty()) {
        
        const auto pass = dfsStack.top();
        dfsStack.pop();

        if (pass->Mark() == eVisited)
            continue;
        if (pass->Mark() == eSeen)
            throw Common::Exceptions::InvalidUsageError("Render graph can not contain cycles!");

        pass->Mark(eSeen);

        for (const auto output : pass->PassOutputs()) {
            for (const auto neighbor: GetPassesWithInputResource(output, mTasks))
                dfsStack.emplace(neighbor);
        }

        pass->Mark(eVisited);
        
        /* Construct PassUsageInfo */ 
        order.emplace_back(pass);
    }

    /* Go through and build the resources and synchronization */
    for (auto it = order.rbegin(); it != order.rend(); it++) {

    }
}