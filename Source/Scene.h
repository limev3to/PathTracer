#pragma once
#pragma once
#include "Framebuffer.h"
#include "Camera.h"
#include "Object.h"
#include <memory>

class Scene
{
public:
	Scene() = default;

	void Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples = 1, size_t depth = 1);
	void AddObject(std::unique_ptr<Object> object);

private:
	glm::vec3 GetSkyColor(const Ray& ray) const;
	glm::vec3 Trace(const Ray& ray, size_t depth);

private:
	std::vector<std::unique_ptr<Object>> m_objects;
	glm::vec3 m_skyTop{ 0.5f, 0.7f, 1.0f };
	glm::vec3 m_skyBottom{ 1.0f, 1.0f, 1.0f };
};