#pragma once

namespace Kili::Util
{
    inline glm::mat4 mvpFromTransform(const glm::vec3& position, const glm::quat& rotation, const glm::vec3& scale)
    {
        glm::mat4 matrix(1.0f);
        matrix = glm::translate(matrix, position);
        matrix *= glm::mat4_cast(rotation);
        matrix = glm::scale(matrix, scale);
        return matrix;
    }
};
