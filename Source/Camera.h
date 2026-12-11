#pragma once
#include "Ray.h"

class Camera
{
public:
	Camera(float aspectRatio = 1.0f) :
		m_aspectRatio{ aspectRatio }
	{
		CalculateViewport();
	}
	Camera(const glm::vec3& eye, float aspectRatio = 1.0f) : m_aspectRatio(aspectRatio), m_eye(eye)
	{
		CalculateViewport();
	}
	Camera(const glm::vec3& eye, const glm::vec3& lookAt, float aspectRatio = 1.0f) : m_aspectRatio(aspectRatio), m_eye(eye), m_forward(glm::normalize(lookAt - eye))
	{
		m_right = glm::normalize(glm::cross(m_forward, glm::vec3(0.0f, 1.0f, 0.0f)));
		m_up = glm::cross(m_right, m_forward);

		CalculateViewport();
	}

	void SetEye(const glm::vec3& eye) { m_eye = eye; }

	Ray GetRay(const glm::vec2& uv) const;

private:
	void CalculateViewport();

public:
	glm::vec3 m_eye{ 0, 0, 0 };
	float m_aspectRatio{ 1.0f };

	glm::vec3 m_forward{ 0, 0, -1 }; // TODO: forward vector use -1 for z
	glm::vec3 m_up{ 0, 1, 0 }; // TODO: up vector
	glm::vec3 m_right{ 1, 0, 0 }; // TODO: right vector

	glm::vec3 m_lowerLeft{ 0 };
	glm::vec3 m_horizontal{ 0 };
	glm::vec3 m_vertical{ 0 };
};