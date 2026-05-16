#include "renderer_sdl.h"
#include <iostream>

RendererSDL::RendererSDL(const std::string& title, int width, int height)
    : windowTitle(title), windowWidth(width), windowHeight(height), window(nullptr), renderer(nullptr) {
}

RendererSDL::~RendererSDL() {
    if (renderer) {
        SDL_DestroyRenderer(renderer);
    }
    if (window) {
        SDL_DestroyWindow(window);
    }
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

bool RendererSDL::initialize() {
    if (SDL_InitSubSystem(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL_Init error: " << SDL_GetError() << "\n";
        return false;
    }

    window = SDL_CreateWindow(windowTitle.c_str(),
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              windowWidth,
                              windowHeight,
                              SDL_WINDOW_SHOWN);

    if (!window) {
        std::cerr << "SDL_CreateWindow error: " << SDL_GetError() << "\n";
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        std::cerr << "SDL_CreateRenderer error: " << SDL_GetError() << "\n";
        return false;
    }

    return true;
}

bool RendererSDL::processEvents() {
    SDL_Event e;
    while (SDL_PollEvent(&e) != 0) {
        if (e.type == SDL_QUIT) {
            return false;
        }
    }
    return true;
}

void RendererSDL::draw(const std::vector<float>& samples) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    if (!samples.empty()) {
        const int numBars = 64;
        if (previousSamples.size() != numBars) {
            previousSamples.assign(numBars, 0.0f);
        }

        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        
        float barWidthF = static_cast<float>(windowWidth) / numBars;
        int samplesPerBar = samples.size() / numBars;
        if (samplesPerBar < 1) samplesPerBar = 1;

        for (int i = 0; i < numBars; ++i) {
            float sum = 0.0f;
            int startIdx = i * samplesPerBar;
            int endIdx = startIdx + samplesPerBar;
            if (endIdx > samples.size()) endIdx = samples.size();

            for (int j = startIdx; j < endIdx; ++j) {
                float val = samples[j];
                if (val < 0.0f) val = -val;
                sum += val;
            }
            
            float targetVal = 0.0f;
            if (endIdx > startIdx) {
                targetVal = sum / (endIdx - startIdx);
            }
            
            targetVal *= 2.5f;

            float currentVal = previousSamples[i];
            if (targetVal > currentVal) {
                currentVal = currentVal + (targetVal - currentVal) * 0.5f;
            } else {
                currentVal = currentVal * 0.85f;
            }
            previousSamples[i] = currentVal;

            int barHeight = static_cast<int>(currentVal * windowHeight);
            if (barHeight > windowHeight) barHeight = windowHeight;

            SDL_Rect rect;
            rect.x = static_cast<int>(i * barWidthF);
            rect.y = windowHeight - barHeight;
            rect.w = static_cast<int>(barWidthF) - 2;
            if (rect.w < 1) rect.w = 1;
            rect.h = barHeight;

            SDL_RenderFillRect(renderer, &rect);
        }
    }

    SDL_RenderPresent(renderer);
}
