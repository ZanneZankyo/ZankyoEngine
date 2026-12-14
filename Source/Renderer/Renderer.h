#pragma once
#include <functional>

#include "EngineCore.h"
#include "RHI/RHI.h"
#include <vector>

#include "View.h"

class InstancedPrimitive;
class Primitive;
class RHICommandBuffer;
class RHIBuffer;
class RHISemaphore;
class RHIFence;

class Renderer
{
    using RenderCommand = std::function<void(Renderer&, RHICommandBuffer&)>;
public:
    Renderer();
    ~Renderer();
    void Render();
    void BeginRender();
    void RecordRegisteredRenderCommands();
    void SetFullScreenView() const;
    void SubmitAndEndRender();
    void RegisterRenderCommand(RenderCommand&& renderCommand);
    void DrawPrimitiveInstanced(InstancedPrimitive& primitive);
    void SetView(const View& view);
    uint32 GetFrameIndex() const { return FrameIndex; }

    static Renderer* GetInstance();
private:
    
    void SetFrameConstants(Renderer& renderer, RHICommandBuffer& commandBuffer);
    RHICommandBuffer& GetCommandBuffer() const;
    
    std::vector<UniquePtr<RHISemaphore>> PresentCompleteSemaphores;
    std::vector<UniquePtr<RHIFence>> InFlightFences;
    uint32 FrameIndex = 0;
    uint32 SwapChainIndex = 0;
    std::vector<RenderCommand> ViewRenderCommands;
    std::vector<RenderCommand> RenderCommands;
    std::vector<RenderCommand> PrimitiveRenderCommands;
    std::atomic_bool IsRecordingCommandBuffer = false;
    
    View RenderView;
};
