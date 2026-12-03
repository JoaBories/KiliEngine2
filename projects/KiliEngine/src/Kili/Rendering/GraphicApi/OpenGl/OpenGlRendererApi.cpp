#include "klpch.h"
#include "OpenGlRendererApi.h"

void Kili::OpenGlRendererApi::clear(const glm::vec4& clearColor)
{
    glClearColor(clearColor.x, clearColor.y, clearColor.z, clearColor.w);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Kili::OpenGlRendererApi::setPolygonMode(const PolygonMode polygonMode, const FaceSelect face)
{    
    glPolygonMode(toGlFace(face), toGlPolygonMode(polygonMode));
}

void Kili::OpenGlRendererApi::setLineParam(const float width, const bool smooth)
{
    if (smooth) glEnable(GL_LINE_SMOOTH);
    else glDisable(GL_LINE_SMOOTH);
    
    glLineWidth(width);
}

void Kili::OpenGlRendererApi::setPointParam(const float size, const bool smooth)
{
    glPointSize(size);
}

void Kili::OpenGlRendererApi::setCulling(const bool enabled, const FaceSelect face)
{
    if (enabled) glEnable(GL_CULL_FACE);
    else glDisable(GL_CULL_FACE);

    glCullFace(toGlFace(face));
}

void Kili::OpenGlRendererApi::drawPoints(const VertexArray* vertexArray)
{
    glDrawArrays(GL_POINTS, 0, vertexArray->getVertexCount());
}

void Kili::OpenGlRendererApi::drawLines(const VertexArray* vertexArray)
{
    glDrawArrays(GL_LINES, 0, vertexArray->getVertexCount());
}

void Kili::OpenGlRendererApi::drawLinesIndexed(const VertexArray* vertexArray)
{
    glDrawElements(GL_LINES, vertexArray->getIndexBuffer()->count(), GL_UNSIGNED_INT, nullptr);
}

void Kili::OpenGlRendererApi::drawTriangle(const VertexArray* vertexArray)
{
    glDrawArrays(GL_TRIANGLES, 0, vertexArray->getVertexCount());
}

void Kili::OpenGlRendererApi::drawTriangleIndexed(const VertexArray* vertexArray)
{
    if (!vertexArray->getIndexBuffer())
    {
        LOG_WARNING("No index buffer for drawIndexed(). Falling back to draw()");
        drawTriangle(vertexArray);
        return;
    }
    
    glDrawElements(GL_TRIANGLES, vertexArray->getIndexBuffer()->count(), GL_UNSIGNED_INT, nullptr);
}

void Kili::OpenGlRendererApi::setMsaa(const int samples) const
{
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, samples);
}

void Kili::OpenGlRendererApi::resizeRenderBuffer(const uint32_t width, const uint32_t height)
{
    glViewport(0, 0, width, height);
}
