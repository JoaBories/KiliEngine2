#pragma once

#include "Kili/Rendering/RHI/VertexArray.h"

namespace Kili
{    
    enum class GraphicApi : char
    {
        None = 0,
        OpenGl = 1,
    };
    
    enum class PolygonMode : char
    {
        Point = 0,
        Line = 1,
        Face = 2,
    };
    
    enum class FaceSelect : char
    {
        Front = 0,
        Back = 1,
        FrontAndBack = 2,
    };
    
    inline std::string toString(const GraphicApi e)
    {
        switch (e)
        {
            case GraphicApi::None: return "None";
            case GraphicApi::OpenGl: return "OpenGl";
        }
        
        return "Unknown";
    }
    
    class RendererApi
    {
    private:
        static GraphicApi mApi;
        
    public:
        virtual ~RendererApi() = default;
        
        [[nodiscard]] static GraphicApi getApi() { return mApi; }
        [[nodiscard]] static RendererApi* create();
        
        // Draw
        inline virtual void drawPoints(const VertexArray* vertexArray) = 0;
        inline virtual void drawLines(const VertexArray* vertexArray) = 0;
        inline virtual void drawLinesIndexed(const VertexArray* vertexArray) = 0;
        inline virtual void drawTriangle(const VertexArray* vertexArray) = 0;
        inline virtual void drawTriangleIndexed(const VertexArray* vertexArray) = 0;
        
        // Clear
        inline virtual void clear(const glm::vec4& clearColor) = 0;
        
        // Parameters
        inline virtual void setPolygonMode(PolygonMode polygonMode, FaceSelect face) = 0;
        inline virtual void setLineParam(float width, bool smooth) = 0;
        inline virtual void setPointParam(float size, bool smooth) = 0;
        inline virtual void setCulling(bool enabled, FaceSelect face) = 0;
        
        // Utils
        inline virtual void setVsync(bool enabled) = 0;
        [[nodiscard]] inline virtual bool isVsync() const = 0;
        
        inline virtual void setMsaa(int samples) const = 0;
        
        inline virtual void resizeRenderBuffer(uint32_t width, uint32_t height) = 0;

        [[nodiscard]] inline virtual int getWindowFlag() const = 0;
    };
}