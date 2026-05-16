#include "visualizer_core.h"
#include <iostream>

struct OCPulseVisualizer {
    VisualizerCore core;
    OCPulseVisualizer(const char* title, int width, int height) : core(title, width, height) {}
};

extern "C" {

OCPulseVisualizer* ocpulse_create(const char* window_title, int width, int height) {
    try {
        return new OCPulseVisualizer(window_title, width, height);
    } catch (...) {
        return nullptr;
    }
}

int ocpulse_run(OCPulseVisualizer* visualizer) {
    if (!visualizer) return -1;
    return visualizer->core.run();
}

void ocpulse_destroy(OCPulseVisualizer* visualizer) {
    delete visualizer;
}

}

VisualizerCore::VisualizerCore(const char* title, int width, int height) {
    renderer = std::make_unique<RendererSDL>(title, width, height);
    audioCapture = AudioCapture::create();
    
    if (audioCapture) {
        audioCapture->setCallback([this](const std::vector<float>& s) { audioCallback(s); });
    }
}

VisualizerCore::~VisualizerCore() {
    if (audioCapture) {
        audioCapture->stop();
    }
}

int VisualizerCore::run() {
    if (!renderer->initialize()) {
        return -1;
    }

    if (audioCapture) {
        if (!audioCapture->initialize() || !audioCapture->start()) {
            std::cerr << "Failed to initialize or start audio capture\n";
        }
    } else {
        std::cerr << "No audio capture backend available\n";
    }

    bool running = true;
    while (running) {
        if (!renderer->processEvents()) {
            running = false;
            break;
        }

        std::vector<float> renderData;
        {
            std::lock_guard<std::mutex> lock(sampleMutex);
            renderData = currentSamples;
        }

        renderer->draw(renderData);
    }

    if (audioCapture) {
        audioCapture->stop();
    }

    return 0;
}

void VisualizerCore::audioCallback(const std::vector<float>& samples) {
    std::lock_guard<std::mutex> lock(sampleMutex);
    currentSamples = samples;
}
