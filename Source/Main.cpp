#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"

#include <cstdlib>

glm::vec3 RayColor(const Ray& ray)
{
    // normalize ray direction
    glm::vec3 direction = glm::normalize(ray.m_direction);

    // remap the y direction from [-1, 1] to [0, 1]
    // downward rays have smaller t values, while upward rays have larger t values
    float t = (direction.y + 1.0f) * 0.5f;

    // define the bottom and top colors of the sky gradient
    glm::vec3 white{ 1.0f, 1.0f, 1.0f };
    glm::vec3 blue{ 0.5f, 0.7f, 1.0f };

    // linearly interpolate between white and blue using t.
    return glm::mix(white, blue, t);
}

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;
    
    constexpr float aspectRatio = WIDTH / HEIGHT;

    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

    Camera camera;
    camera.m_aspectRatio = aspectRatio;

    Scene scene{};



    scene.AddObject(std::make_unique<Sphere>(glm::vec3(0, 0, -5), 1.0f, glm::vec3(0, 0, 0)));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3(0, 1, -2), 0.1f, glm::vec3(0, 0, 1)));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3(4, 0, -6), 0.5f, glm::vec3(0, 1, 0)));

    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0, 1, 0, }, glm::vec3{ 0, 1, 0 }, glm::vec3{ 0, 1, 1 }));

    bool quit = false;

    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                quit = true;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE)
                quit = true;
        }

        if (quit)
            break;

        // Clear the framebuffer to black.
        framebuffer.Clear();

        scene.Render(framebuffer, camera);

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}