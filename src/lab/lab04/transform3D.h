#pragma once

#include "utils/glm_utils.h"


namespace transform3D
{
    // Translation matrix
    inline glm::mat4 Translate(float translateX, float translateY, float translateZ)
    {
        // TODO(student): Ex. 1
        return glm::mat4(1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f,
            translateX, translateY, translateZ, 1.0f);
    }

    // Scaling matrix
    inline glm::mat4 Scale(float scaleX, float scaleY, float scaleZ)
    {
        // TODO(student): Ex. 1
        return glm::mat4(scaleX, 0.0f, 0.0f, 0.0f,
            0.0f, scaleY, 0.0f, 0.0f,
            0.0f, 0.0f, scaleZ, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f);
    }

    // Rotation matrix relative to the OZ axis
    inline glm::mat4 RotateOZ(float radians)
    {
        // TODO(student): Ex. 1
        return glm::mat4(cos(radians), sin(radians), 0.0f, 0.0f,
            -sin(radians), cos(radians), 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f);
    }

    // Rotation matrix relative to the OY axis
    inline glm::mat4 RotateOY(float radians)
    {
        // TODO(student): Ex. 1
        return glm::mat4(cos(radians), 0.0f, -sin(radians), 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            sin(radians), 0.0f, cos(radians), 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f);
    }

    // Rotate matrix relative to the OX axis
    inline glm::mat4 RotateOX(float radians)
    {
        // TODO(student): Ex. 1
        return glm::mat4(1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, cos(radians), sin(radians), 0.0f,
            0.0f, -sin(radians), cos(radians), 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f);
    }

    // Perspective projection matrix
    inline glm::mat4 Perspective(
        float fovy, float aspect, float zNear, float zFar)
    {
        // TODO(student): Ex. 2
        return glm::mat4(1.0f / (tan(fovy / 2.0f) * aspect), 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f / tan(fovy / 2.0f), 0.0f, 0.0f,
            0.0f, 0.0f, -(zFar + zNear) / (zFar - zNear), -1.0f,
            0.0f, 0.0f, (-2.0f * zFar * zNear) / (zFar - zNear), 0.0f);
    }

    // View matrix
    inline glm::mat4 View(
        const glm::vec3& position,
        const glm::vec3& forward,
        const glm::vec3& right,
        const glm::vec3& up)
    {   
        // TODO(student): Ex. 4 - `forward` is the camera's OZ axis, which points behind the camera
        glm::mat4 RU = glm::mat4(right.x, up.x, forward.x, 0.0f,
            right.y, up.y, forward.y, 0.0f,
            right.z, up.z, forward.z, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f);

		glm::mat4 F = glm::mat4(1.0f, 0.0f, 0.0f, 0.0f,
			0.0f, 1.0f, 0.0f, 0.0f,
			0.0f, 0.0f, 1.0f, 0.0f,
			-position.x, -position.y, -position.z, 1.0f);

        return RU * F;
    }

}   // namespace transform3D
