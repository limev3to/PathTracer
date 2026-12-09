#include "Scene.h"

void Scene::Render(Framebuffer& framebuffer, Camera& camera)
{
    int height = framebuffer.GetHeight();
    int width = framebuffer.GetWidth();

    // Trace rays of all screen pixels
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            // Convert pixel coordinates to UV coordinates
            glm::vec2 uv = { ((float)x) / width, ((float)y) / height };

            // Generate a ray using the camera
            Ray ray = camera.GetRay(uv);

            // Calculate the color returned by the ray
            glm::vec3 rayColor = GetSkyColor(ray);

            // Set the framebuffer pixel to the color
            framebuffer.SetPixel(x, y, rayColor);
        }
    }

    // Upload the pixel data to the SDL texture
    framebuffer.Update();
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