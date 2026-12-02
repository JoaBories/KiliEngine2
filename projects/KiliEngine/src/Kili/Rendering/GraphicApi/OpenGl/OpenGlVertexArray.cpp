#include "klpch.h"
#include "OpenGlVertexArray.h"

#include "Kili/Rendering/GraphicApi/OpenGl/OpenGLShader.h"

#pragma region Vertex buffer

Kili::OpenGlVertexBuffer::OpenGlVertexBuffer(const float* vertices, const uint32_t size)
{
    glCreateBuffers(1, &mId);
    glBindBuffer(GL_ARRAY_BUFFER, mId);
    
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
}

Kili::OpenGlVertexBuffer::~OpenGlVertexBuffer()
{
    glDeleteBuffers(1, &mId);
}

void Kili::OpenGlVertexBuffer::use() const
{
    glBindBuffer(GL_ARRAY_BUFFER, mId);
}

#pragma endregion

#pragma region IndexBuffer

Kili::OpenGlIndexBuffer::OpenGlIndexBuffer(const uint32_t* indices, const uint32_t count) :
    mIndexCount(count)
{
    glCreateBuffers(1, &mId);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mId);

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(uint32_t), indices, GL_STATIC_DRAW);
}

Kili::OpenGlIndexBuffer::~OpenGlIndexBuffer()
{
    glDeleteBuffers(1, &mId);
}

void Kili::OpenGlIndexBuffer::use() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mId);
}

#pragma endregion

#pragma region VertexArray

Kili::OpenGlVertexArray::OpenGlVertexArray() : mVertexCount(0)
{
    glCreateVertexArrays(1, &mId);
}

Kili::OpenGlVertexArray::~OpenGlVertexArray()
{
    glDeleteVertexArrays(1, &mId);

    for (const VertexBuffer* vertexBuffer : mVertexBuffers) if (vertexBuffer) delete vertexBuffer;
    if (mIndexBuffer) delete mIndexBuffer;
}

void Kili::OpenGlVertexArray::use() const
{
    glBindVertexArray(mId);
}

void Kili::OpenGlVertexArray::addVertexBuffer(VertexBuffer* vertexBuffer)
{
    if (vertexBuffer->getLayout().getElements().empty()) LOG_WARNING("Vertex buffer has no layout");
    
    glBindVertexArray(mId);
    vertexBuffer->use();
    
    uint32_t index = 0;
    for (const auto& element : vertexBuffer->getLayout())
    {
        glEnableVertexAttribArray(index);
        glVertexAttribPointer(index, 
            ShaderDataTypeCount(element.type), ShaderDataTypeToOpenGl(element.type), 
            element.normalized ? GL_TRUE : GL_FALSE, vertexBuffer->getLayout().getStride(), 
            reinterpret_cast<const void*>(element.offset));
            
        index++;
    }
    
    mVertexBuffers.push_back(vertexBuffer);
}

void Kili::OpenGlVertexArray::setIndexBuffer(IndexBuffer* indexBuffer)
{
    glBindVertexArray(mId);
    indexBuffer->use();
    
    mIndexBuffer = indexBuffer;
}

#pragma endregion