#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Scene.h"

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

    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

    float aspectRatio = WIDTH / HEIGHT;

    Camera camera;
    camera.m_aspectRatio = aspectRatio;

    Scene scene{};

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

    // generate rays into viewport
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            // convert pixels to normalized uv coordinates
            float u = (x + 0.5f) / WIDTH;
            float v = 1 - ((y + 0.5f) / HEIGHT);
            glm::vec2 uv{ u, v };

            // generate ray from camera through viewport
            Ray ray = camera.GetRay(uv);

            // get color from ray
            glm::vec3 color = RayColor(ray);

            // set the framebuffer pixel
            framebuffer.SetPixel(x, y, color);
        }
    }


        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}