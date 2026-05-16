#include "ocpulse_visualizer.h"

int main(int argc, char* argv[]) {
    OCPulseVisualizer* visualizer = ocpulse_create("ocpulse-visualizer Example", 800, 600);
    if (!visualizer) {
        return -1;
    }

    int result = ocpulse_run(visualizer);

    ocpulse_destroy(visualizer);

    return result;
}
