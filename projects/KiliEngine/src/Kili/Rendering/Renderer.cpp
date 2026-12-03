#include "klpch.h"
#include "Renderer.h"

#include <array>

#include "Kili/Utils.h"
#include "Kili/AssetManager/AssetManager.h"
#include "Kili/Core/TimeClock.h"
#include "Kili/Core/Events/WindowEvent.h"

namespace
{
    std::vector<std::string> gColliderShaderPaths = {"resources/Engine/EngineCollider.vert", "resources/Engine/EngineCollider.frag"};
    std::string gBoxColliderMeshPath = {"resources/Engine/EngineCube.obj"};
    
#define CUBE_V1  0.5f,  0.5f,  0.5f
#define CUBE_V2  0.5f, -0.5f,  0.5f
#define CUBE_V3 -0.5f,  0.5f,  0.5f
#define CUBE_V4 -0.5f, -0.5f,  0.5f
#define CUBE_V5  0.5f,  0.5f, -0.5f
#define CUBE_V6  0.5f, -0.5f, -0.5f
#define CUBE_V7 -0.5f,  0.5f, -0.5f
#define CUBE_V8 -0.5f, -0.5f, -0.5f
    
    float cubeVerticesLine[72] = {
        CUBE_V1, CUBE_V2, CUBE_V2, CUBE_V4, CUBE_V4, CUBE_V3, CUBE_V3, CUBE_V1,
        CUBE_V5, CUBE_V6, CUBE_V6, CUBE_V8, CUBE_V8, CUBE_V7, CUBE_V7, CUBE_V5,
        CUBE_V1, CUBE_V5, CUBE_V2, CUBE_V6, CUBE_V3, CUBE_V7, CUBE_V4, CUBE_V8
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
    
    void Renderer::loadRendererResources()
    {
        
#ifdef KL_DEBUG
        mColliderShader = Shader::create(gColliderShaderPaths);
        
        mDebugBoxMesh = VertexArray::create();
        VertexBuffer* vertexBuffer = VertexBuffer::create(cubeVerticesLine, 72 * sizeof(float));
        
        const BufferLayout layout = { { "position", ShaderDataType::Float3 } };
        vertexBuffer->setLayout(layout);
    
        mDebugBoxMesh->addVertexBuffer(vertexBuffer);
        mDebugBoxMesh->setVertexCount(24);
#endif
    }
    
    void Renderer::unloadRendererResources()
    {
        
#ifdef KL_DEBUG
        delete mDebugBoxMesh;
#endif
    }

    void Renderer::beginScene(const std::shared_ptr<Camera>& camera)
    {
        RenderCommand::clear(glm::vec4(0.45f, 0.45f, 1.0f, 1.0f));
        
        RenderCommand::setPolygonMode(PolygonMode::Face, FaceSelect::FrontAndBack);
        RenderCommand::setCulling(true, FaceSelect::Back);
        RenderCommand::setLineParam(1.0f, false);
        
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

    void Renderer::submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<Mesh>& mesh, const WorldTransform& transform)
    {
        shader->use();
        shader->setMat4("uViewProjMatrix", mViewProjMatrix);
        shader->setMat4("uTransform", transform.getTransformMatrix());
        shader->setFloat("uTime", static_cast<float>(TimeClock::time()));
    
        mesh->getVertexArray()->use();
        if (mesh->getVertexArray()->getIndexBuffer()) RenderCommand::drawTrianglesIndexed(mesh->getVertexArray());
        else if (mesh->getVertexArray()->getVertexCount()) RenderCommand::drawTriangles(mesh->getVertexArray());
    }

#ifdef KL_DEBUG
    
    std::unique_ptr<Shader> Renderer::mColliderShader = nullptr;
    VertexArray* Renderer::mDebugBoxMesh = nullptr;
    
    std::array<glm::mat4, MAX_DEBUG_PRIMITIVES> Renderer::mDebugBoxesMatrix{};
    std::array<glm::vec4, MAX_DEBUG_PRIMITIVES> Renderer::mDebugBoxesColor{};
    
    uint32_t Renderer::mCurrentDebugBoxSlot = 0;

    void Renderer::flushDebugBoxes()
    {
        if (mCurrentDebugBoxSlot == 0) return;
        
        RenderCommand::setCulling(false);
        RenderCommand::setPolygonMode(PolygonMode::Line, FaceSelect::FrontAndBack);
        
        RenderCommand::setLineParam(3.0f, true);
        
        mColliderShader->use();
        mColliderShader->setMat4("uViewProjMatrix", mViewProjMatrix);
        
        for (uint32_t i = 0; i < mCurrentDebugBoxSlot; i++)
        {
            mColliderShader->setMat4("uTransform", mDebugBoxesMatrix[i]);
            mColliderShader->setVec4("uColor", mDebugBoxesColor[i]);
            RenderCommand::drawLines(mDebugBoxMesh);
        }
        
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
        mDebugBoxesMatrix[mCurrentDebugBoxSlot] = matrix;
        mDebugBoxesColor[mCurrentDebugBoxSlot] = color;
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
        
        mDebugBoxesMatrix[mCurrentDebugBoxSlot] = matrix;
        mDebugBoxesColor[mCurrentDebugBoxSlot] = color;
        mCurrentDebugBoxSlot++;
        return true;
    }

#endif
}
