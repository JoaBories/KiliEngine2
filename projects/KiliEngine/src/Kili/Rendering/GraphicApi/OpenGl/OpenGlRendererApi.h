#pragma once
#include "Kili/Rendering/RHI/RendererApi.h"

namespace Kili
{
    constexpr GLenum toGlPolygonMode(const PolygonMode polygonMode)
    {
        switch (polygonMode)
        {
            case PolygonMode::Point: return GL_POINT;
            case PolygonMode::Line:  return GL_LINE;
            case PolygonMode::Face:  return GL_FILL;
        }
        
        return GL_FILL;
    };
    
    constexpr GLenum toGlFace(const FaceSelect face)
    {
        switch (face)
        {
            case FaceSelect::Front: return GL_FRONT;
            case FaceSelect::Back: return GL_BACK;
            case FaceSelect::FrontAndBack: return GL_FRONT_AND_BACK;
        }
        
        return GL_FRONT_AND_BACK;
    }
    
    class OpenGlRendererApi : public RendererApi
    {
    public:
        void drawPoints(const VertexArray* vertexArray) override;
        void drawLines(const VertexArray* vertexArray) override;
        void drawLinesIndexed(const VertexArray* vertexArray) override;
        void drawTriangle(const VertexArray* vertexArray) override;
        void drawTriangleIndexed(const VertexArray* vertexArray) override;
        
        void clear(const glm::vec4& clearColor) override;
        
        void setPolygonMode(PolygonMode polygonMode, FaceSelect face) override;
        void setLineParam(float width, bool smooth) override;
        void setPointParam(float size, bool smooth) override;
        void setCulling(bool enabled, FaceSelect face) override;
        
        void setVsync(const bool enabled) override { SDL_GL_SetSwapInterval(enabled); }
        [[nodiscard]] bool isVsync() const override { int interval; SDL_GL_GetSwapInterval(&interval); return interval;  }
        
        void setMsaa(int samples) const override;
        
        void resizeRenderBuffer(uint32_t width, uint32_t height) override;
        
        [[nodiscard]] int getWindowFlag() const override { return SDL_WINDOW_OPENGL; }
    };
}