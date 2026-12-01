#include "klpch.h"
#include "Transform.h"

#include "Utils.h"
#include "FileReadWrite/ReadWriteUtils.h"

namespace Kili
{
    void Transform::rotate(const glm::quat& rotation)
    {
        mRotation = rotation * mRotation;
        mRotation = glm::normalize(mRotation);
    }

    void Transform::rotate(const glm::vec3& axis, const float angle)
    {
        mRotation = glm::angleAxis(angle, axis) * mRotation;
        mRotation = glm::normalize(mRotation);
    }

    void WorldTransform::recomputeWorldTransformMatrix() const
    {
        if (!mNeedUpdate) return;
        mNeedUpdate = false;
        mTransformMatrix = Util::mvpFromTransform(mTransform.position(), mTransform.rotation(), mTransform.scale());
    }
}
