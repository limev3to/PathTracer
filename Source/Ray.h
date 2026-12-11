#pragma once
#include <glm/glm.hpp>
#include <memory>

class Ray {

public:
    glm::vec3 m_origin;
    glm::vec3 m_direction;

    Ray() = default;
    Ray(const glm::vec3& newOrigin, const glm::vec3& newDirection) 
    {
        m_origin = newOrigin;
        m_direction = newDirection;
    }

    glm::vec3 at(float t) const
    {
        return m_origin + t * m_direction;
    }

    glm::vec3 operator*(float t) const
    {
        return at(t);
    }

};

struct HitRecord
{
    float t = 0;
    glm::vec3 point{};
    std::shared_ptr<class Material> material;
    glm::vec3 normal{};
};
