#pragma once
#include "ocpulse_visualizer.h"
#include "cava_wrapper.h"
#include "renderer_sdl.h"
#include <memory>
#include <mutex>
#include <vector>

class VisualizerCore {
public:
    VisualizerCore(const char* title, int width, int height);
    ~VisualizerCore();

    int run();

private:
    void audioCallback(const std::vector<float>& samples);

    std::unique_ptr<RendererSDL> renderer;
    std::unique_ptr<CavaWrapper> cavaWrapper;
    
    std::vector<float> currentSamples;
    std::mutex sampleMutex;
};
