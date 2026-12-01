#include "klpch.h"
#include "Renderer.h"

#include <array>

#include "Kili/Utils.h"
#include "Kili/Core/TimeClock.h"
#include "Kili/Core/Events/WindowEvent.h"

namespace
{
    std::vector<std::string> gColliderShaderPaths = {"resources/Engine/EngineCollider.vert", "resources/Engine/EngineCollider.frag"};
    std::array gDebugBoxVertices = {
        -0.5f, -0.5f,  0.5f,
         0.5f, -0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,
            
         0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        -0.5f,  0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
            
        -0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f, -0.5f,
            
         0.5f, -0.5f,  0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
         0.5f,  0.5f,  0.5f,
            
        -0.5f,  0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
         0.5f,  0.5f, -0.5f,
        -0.5f,  0.5f, -0.5f,
            
        -0.5f, -0.5f, -0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f, -0.5f,  0.5f,
        -0.5f, -0.5f,  0.5f,
    };
}

namespace Kili
{
    glm::vec2 Renderer::mScreenSize = glm::vec2();
    
    glm::mat4 Renderer::mViewMatrix = glm::mat4();
    glm::mat4 Renderer::mProjMatrix = glm::mat4();
    glm::mat4 Renderer::mViewProjMatrix = glm::mat4();
    
    void Renderer::onEvent(const IEvent& event)
    {
    }

    void Renderer::resizeRenderer(const uint32_t width, const uint32_t height)
    {
        mScreenSize.x = static_cast<float>(width);
        mScreenSize.y = static_cast<float>(height);
        
        RenderCommand::resizeRenderBuffer(width, height);
    }
    
    void Renderer::beginScene(const std::shared_ptr<Camera>& camera)
    {
        RenderCommand::clear(glm::vec4(0.45f, 0.45f, 1.0f, 1.0f));
        
        if (!camera)
        {
            return;
        }
        
        camera->recalculate();
        mViewMatrix = camera->getViewMatrix();
        mProjMatrix = camera->getProjMatrix();
        mViewProjMatrix = camera->getViewProjMatrix();
    }

    void Renderer::endScene()
    {
        
#ifdef KL_DEBUG
        flushDebugBoxes();
#endif
    }

    void Renderer::submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>& vertexArray, const WorldTransform& transform)
    {
        shader->use();
        shader->setMat4("uViewProjMatrix", mViewProjMatrix);
        shader->setMat4("uTransform", transform.getTransformMatrix());
        shader->setFloat("uTime", static_cast<float>(TimeClock::time()));
    
        vertexArray->use();
        if (vertexArray->getIndexBuffer()) RenderCommand::drawIndexed(vertexArray);
        else if (vertexArray->getVertexCount()) RenderCommand::draw(vertexArray);
    }

#ifdef KL_DEBUG
    
    std::unique_ptr<Shader> Renderer::mColliderShader = nullptr;
    
    std::array<Renderer::DebugBox, MAX_DEBUG_PRIMITIVES> Renderer::mDebugBoxes{};
    uint32_t Renderer::mCurrentDebugBoxSlot = 0;

    void Renderer::flushDebugBoxes()
    {
        if (!mColliderShader) mColliderShader = Shader::create(gColliderShaderPaths);
        if (!mDebugBoxVAO)
        {
            mDebugBoxVAO = VertexArray::create();
            std::shared_ptr<VertexBuffer> vertexBuffer = VertexBuffer::create(gDebugBoxVertices.data(), sizeof(gDebugBoxVertices));
            vertexBuffer->setLayout({})
        }
        if (mCurrentDebugBoxSlot == 0) return;
        
        RenderCommand::setCulling(false);
        RenderCommand::setPolygonMode(PolygonMode::Line, FaceSelect::FrontAndBack);
        
        mColliderShader->use();
        mColliderShader->setMat4("uViewProjMatrix", mViewProjMatrix);
        
        for (uint32_t i = 0; i < mCurrentDebugBoxSlot; i++)
        {
            mColliderShader->setMat4("uTransform", mDebugBoxes[i].matrix);
            mColliderShader->setVec4("uColor", mDebugBoxes[i].color);
            RenderCommand::drawIndexed()
        }
        
        RenderCommand::setPolygonMode(PolygonMode::Face, FaceSelect::FrontAndBack);
        
        mCurrentDebugBoxSlot = 0;
    }

    bool Renderer::drawDebugBox(const glm::vec3& position, const glm::quat& rotation, const glm::vec3& scale,
                                const glm::vec4& color)
    {
        if (const uint32_t n = mCurrentDebugBoxSlot+1; n >= MAX_DEBUG_PRIMITIVES)
        {
            LOG_WARNING("Debug Box number exceeds MAX_DEBUG_PRIMITIVES: " + std::to_string(n) + "/" + std::to_string(MAX_DEBUG_PRIMITIVES));
            return false;
        }

        const glm::mat4 matrix = Util::mvpFromTransform(position, rotation, scale);
        mDebugBoxes[mCurrentDebugBoxSlot] = DebugBox(matrix, color);
        mCurrentDebugBoxSlot++;
        return true;
    }

    bool Renderer::drawDebugBox(const glm::mat4& matrix, const glm::vec4& color)
    {
        if (const uint32_t n = mCurrentDebugBoxSlot+1; n >= MAX_DEBUG_PRIMITIVES)
        {
            LOG_WARNING("Debug Box number exceeds MAX_DEBUG_PRIMITIVES: " + std::to_string(n) + "/" + std::to_string(MAX_DEBUG_PRIMITIVES));
            return false;
        }
        
        mDebugBoxes[mCurrentDebugBoxSlot] = DebugBox(matrix, color);
        mCurrentDebugBoxSlot++;
        return true;
    }

#endif
}
