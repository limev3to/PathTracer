#pragma once

#include "Scene.h"
#include "Random.h"
#include "Material.h"
#include <iostream>

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples, size_t depth)
{

    if (numSamples < 1) { return; }

    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            // Accumulate the color contributions for this pixel.
            glm::vec3 color{ 0.0f, 0.0f, 0.0f };

            for (size_t i = 0; i < numSamples; i++)
            {
                // Get a random location within the pixel for this sample.
                glm::vec2 offset = glm::vec2(Random::GetFloat(), Random::GetFloat());

                // Convert pixel coordinates to normalized UV coordinates.
                float u = (x + offset.x) / framebuffer.GetWidth();
                float v = 1.0f - ((y + offset.y) / framebuffer.GetHeight());
                glm::vec2 uv{ u, v };

                // Generate a ray from the camera through the viewport.
                Ray ray = camera.GetRay(uv);

                // Trace the ray and add its color to the pixel's accumulated color.
                color += Trace(ray, depth); 
            }

            // Average the accumulated sample colors.
            glm::vec3 pixelColor = glm::vec3(color.r / numSamples, color.g / numSamples, color.b / numSamples);

            // Set the framebuffer pixel.
            framebuffer.SetPixel(x, y, pixelColor);
        }
        
        //std::cout << (static_cast<float>(y) / framebuffer.GetHeight()) * 100.0f << "%" << std::endl;
    }
}

glm::vec3 Scene::Trace(const Ray& ray, size_t depth)
{
    if (depth == 0) return { 0.0f, 0.0f, 0.0f };

    // find the closest object intersected by this ray
    HitRecord record;
    bool hit = false;
    float closest = std::numeric_limits<float>::infinity();

    for (auto& object : m_objects)
    {
        if (object->Hit(ray, 0.01f, closest, record))
        {
            closest = record.t;
            hit = true;
        }
    }

    // get color from ray
    if (hit)
    {
        glm::vec3 attenuation;
        Ray scatter;

        if (record.material->Scatter(ray, record, attenuation, scatter))
            return attenuation * Trace(scatter, depth - 1);

        return record.material->GetEmission();
    }

    return GetSkyColor(ray);
}

void Scene::AddObject(std::unique_ptr<Object> object)
{
    m_objects.push_back(std::move(object));
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
    // Normalize the ray direction
    glm::vec3 nDirection = glm::normalize(ray.m_direction);

    // Remap the vertical direction to a range of 0 to 1
    float t = (ray.m_direction.y + 1) * 0.5;

    // Define the white and sky blue colors
    glm::vec3 skyBlue = { 0.5, 0.7, 1.0 };
    glm::vec3 white = { 1.0, 1.0, 1.0 };

    // Return the interpolated color
    glm::vec3 rayColor = glm::mix(m_skyTop, m_skyBottom, t);

    return rayColor;
}
