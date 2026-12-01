#pragma once
#include "Mesh.h"
#include "Kili/CameraManager.h"
#include "Kili/Core/Events/Event.h"

#include "Kili/Rendering/RenderCommand.h"
#include "Kili/Rendering/RHI/Shader.h"

#define MAX_DEBUG_PRIMITIVES 4096

//ADDAPI
namespace Kili
{
    class Renderer
    {     
    private:
        static glm::vec2 mScreenSize;
        
        static glm::mat4 mViewMatrix;
        static glm::mat4 mProjMatrix;
        static glm::mat4 mViewProjMatrix;
        
    public:
        static void onEvent(const IEvent& event);
        
        static GraphicApi getApi() { return RenderCommand::getApi(); }
        static std::string getApiName() { return toString(RenderCommand::getApi()); }
        
        static void resizeRenderer(uint32_t width, uint32_t height);
        static glm::vec2 getScreenSize() { return mScreenSize; }
        
        static void loadRendererResources();
        static void unloadRendererResources();
        
        static void beginScene(const std::shared_ptr<Camera>& camera);
        static void endScene();
        
        static void submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>& vertexArray, const WorldTransform& transform);
        
#ifdef KL_DEBUG

    private:
        struct DebugBox
        {
            glm::mat4 matrix;
            glm::vec4 color;
        };
        
        static std::unique_ptr<Shader> mColliderShader;
        static std::shared_ptr<Mesh> mDebugBoxMesh;
        
        static std::array<DebugBox, MAX_DEBUG_PRIMITIVES> mDebugBoxes;
        static uint32_t mCurrentDebugBoxSlot;
        
        static void flushDebugBoxes();
        
    public:
        static bool drawDebugBox(const glm::vec3& position, const glm::quat& rotation, const glm::vec3& scale,
                                 const glm::vec4& color);
        static bool drawDebugBox(const glm::mat4& matrix, const glm::vec4& color);
#endif
    };    
}
