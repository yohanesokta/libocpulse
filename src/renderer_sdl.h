#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include <string>

class RendererSDL {
public:
    RendererSDL(const std::string& title, int width, int height);
    ~RendererSDL();

    bool initialize();
    bool processEvents();
    void draw(const std::vector<float>& samples);

private:
    std::string windowTitle;
    int windowWidth;
    int windowHeight;

    SDL_Window* window;
    SDL_Renderer* renderer;

    std::vector<float> previousSamples;
};
