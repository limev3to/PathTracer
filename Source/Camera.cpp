#pragma once
#include "Camera.h"

Ray Camera::GetRay(const glm::vec2& uv) const
{
    Ray ray;

    // TODO: Set the ray origin.
    ray.m_origin = m_eye;

    // TODO: Calculate the ray direction.
    ray.m_direction = m_lowerLeft + (m_horizontal * uv.x) + (m_vertical * uv.y) - m_eye;

    return ray;
}

void Camera::CalculateViewport()
{
    // TODO: Calculate the viewport dimensions.
    float m_viewportHeight = 2.0;
    float m_viewportWidth = m_viewportHeight * m_aspectRatio;

    // TODO: Calculate the horizontal viewport vector.
    m_horizontal = m_right *= m_viewportWidth;

    // TODO: Calculate the vertical viewport vector.
    m_vertical = m_up *= m_viewportHeight;

    // TODO: Calculate the lower-left viewport position.
    m_lowerLeft = m_eye + m_forward - (m_horizontal * 0.5f) - (m_vertical * 0.5f);
}