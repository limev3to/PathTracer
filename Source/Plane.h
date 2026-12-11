#pragma once
#include "Object.h"
#include <glm/glm.hpp>
#include <memory>

class Plane : public Object
{
public:

	Plane(const glm::vec3& position, glm::vec3 normal, std::shared_ptr<Material> material) : Object(position, material), m_normal(normalize(normal)) {}

	bool Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const override;

private:
	glm::vec3 m_normal = glm::vec3(0);

};