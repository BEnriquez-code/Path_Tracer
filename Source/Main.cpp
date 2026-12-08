#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"

#include <cstdlib>


int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;

    float aspect_ratio = (float)WIDTH / HEIGHT;

    Camera camera = Camera(aspect_ratio);
    Scene scene;


    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 0, 0, -5 },
        1.0f,
        glm::vec3{ 1, 0, 0 }
    ));

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{0, 1, -4},
        1.5f,
        glm::vec3{0,1, 0}
    ));

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 2, 1, -6 },
        2.0f,
        glm::vec3{ 0,0, 1 }
    ));

    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0, -1, 0, }, glm::vec3{ 0, 1, 0 }, glm::vec3{ 0, 1, 1 }));

    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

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
        

        // Upload the pixel data to the SDL texture.

        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}