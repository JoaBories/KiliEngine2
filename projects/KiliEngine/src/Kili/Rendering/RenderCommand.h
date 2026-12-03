#pragma once

#include "Kili/Rendering/RHI/RendererApi.h"

namespace Kili
{
    class RenderCommand
    {
    private:
        static RendererApi* mApi;
        
    public:
        inline static GraphicApi getApi() { return RendererApi::getApi(); }
        
        // Draw
        inline static void drawPoints(const VertexArray* vertexArray) { mApi->drawPoints(vertexArray); }
        inline static void drawLines(const VertexArray* vertexArray) { mApi->drawLines(vertexArray); }
        inline static void drawLinesIndexed(const VertexArray* vertexArray) { mApi->drawLinesIndexed(vertexArray); }
        inline static void drawTriangles(const VertexArray* vertexArray) { mApi->drawTriangle(vertexArray); }
        inline static void drawTrianglesIndexed(const VertexArray* vertexArray) { mApi->drawTriangleIndexed(vertexArray); }
        
        // Clear
        inline static void clear(const glm::vec4& clearColor) { mApi->clear(clearColor); }
        
        // Parameters
        inline static void setPolygonMode(const PolygonMode polygonMode, const FaceSelect face = FaceSelect::FrontAndBack) { mApi->setPolygonMode(polygonMode, face); }
        inline static void setLineParam(const float width, const bool smooth) { mApi->setLineParam(width, smooth); }
        inline static void setPointParam(const float size, const bool smooth) { mApi->setPointParam(size, smooth); }
        inline static void setCulling(const bool enabled, const FaceSelect face = FaceSelect::Back) { mApi->setCulling(enabled, face); }
        
        // Utils
        inline static void setVsync(const bool enabled) { mApi->setVsync(enabled); }
        [[nodiscard]] inline static bool isVsync() { return mApi->isVsync(); }
        
        inline static void setMsaa(const int samples) { mApi->setMsaa(samples); }
        
        inline static void resizeRenderBuffer(const uint32_t width, const uint32_t height) { mApi->resizeRenderBuffer(width, height); }

        [[nodiscard]] inline static int getWindowFlag() { return mApi->getWindowFlag(); }
    };
}
