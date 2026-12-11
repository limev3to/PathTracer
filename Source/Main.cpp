#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"
#include "Material.h"

#include <cstdlib>

constexpr int WIDTH = 1280;
constexpr int HEIGHT = 720;

constexpr float aspectRatio = WIDTH / HEIGHT;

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

    std::shared_ptr<Material> red_material = std::make_shared<Lambertian>(glm::vec3{ .75, 1, .25 });
    std::shared_ptr<Material> green_material = std::make_shared<Lambertian>(glm::vec3{ 0.25, .5, .65 });
    std::shared_ptr<Material> blue_material = std::make_shared<Lambertian>(glm::vec3{ 0, 0, .75 });
    std::shared_ptr<Material> metal_material = std::make_shared<Metal>(glm::vec3{ 0.75, .5, 1 }, 0.2f);
    std::shared_ptr<Material> white_material = std::make_shared<Lambertian>(glm::vec3{ 0.25, .5, .85 });

    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2, 1, -5 }, 1.0f, metal_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -2, 2, -7 }, 2.0f, red_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 3, -1, -3 }, 1.0f, blue_material));
    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0, -1, 0, }, glm::vec3{ 0, 1, 0 }, white_material));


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

        scene.Render(framebuffer, camera, 50, 5);

        framebuffer.Update();

        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}