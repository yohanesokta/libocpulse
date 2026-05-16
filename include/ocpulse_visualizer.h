#ifndef OCPULSE_VISUALIZER_H
#define OCPULSE_VISUALIZER_H

#ifdef _WIN32
  #ifdef BUILD_SHARED_LIBS
    #define OCPULSE_EXPORT __declspec(dllexport)
  #else
    #define OCPULSE_EXPORT __declspec(dllimport)
  #endif
#else
  #define OCPULSE_EXPORT __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OCPulseVisualizer OCPulseVisualizer;

OCPULSE_EXPORT OCPulseVisualizer* ocpulse_create(const char* window_title, int width, int height);

OCPULSE_EXPORT int ocpulse_run(OCPulseVisualizer* visualizer);

OCPULSE_EXPORT void ocpulse_destroy(OCPulseVisualizer* visualizer);

#ifdef __cplusplus
}
#endif

#endif
