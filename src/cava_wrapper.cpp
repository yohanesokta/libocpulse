#include "cava_wrapper.h"
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <cstdlib>
#include <limits.h>

CavaWrapper::CavaWrapper() : cavaPipe(nullptr), running(false) {}

CavaWrapper::~CavaWrapper() {
    stop();
}

std::string CavaWrapper::createTempConfig() {
    std::string path = "/tmp/cava_config_ocpulse";
    std::ofstream cfg(path);
    if (cfg.is_open()) {
        cfg << "[general]\n"
            << "framerate = 60\n"
            << "bars = 64\n"
            << "[output]\n"
            << "method = raw\n"
            << "raw_target = /dev/stdout\n"
            << "data_format = binary\n"
            << "bit_format = 8bit\n";
        cfg.close();
    }
    return path;
}

void CavaWrapper::setCallback(AudioCallback cb) {
    std::lock_guard<std::mutex> lock(cbMutex);
    callback = cb;
}

bool CavaWrapper::start() {
    configPath = createTempConfig();
    
    std::string exePath = "./";
    char result[PATH_MAX];
    ssize_t count = readlink("/proc/self/exe", result, PATH_MAX);
    if (count != -1) {
        std::string path(result, count);
        size_t lastSlash = path.find_last_of('/');
        if (lastSlash != std::string::npos) {
            exePath = path.substr(0, lastSlash + 1);
        }
    }

    std::string cavaBin = exePath + "cava";
    if (access(cavaBin.c_str(), X_OK) != 0) {
        cavaBin = "cava";
        if (system("command -v cava >/dev/null 2>&1") != 0) {
            std::cerr << "CAVA tidak ditemukan di lokal maupun sistem PATH!\n";
            return false;
        }
    }

    std::string cmd = cavaBin + " -p " + configPath;
    cavaPipe = popen(cmd.c_str(), "r");
    if (!cavaPipe) {
        std::cerr << "Gagal membuka pipa cava\n";
        return false;
    }
    
    running = true;
    captureThread = std::thread(&CavaWrapper::captureLoop, this);
    return true;
}

void CavaWrapper::stop() {
    running = false;
    if (captureThread.joinable()) {
        captureThread.join();
    }
    if (cavaPipe) {
        pclose(cavaPipe);
        cavaPipe = nullptr;
    }
}

void CavaWrapper::captureLoop() {
    const int NUM_BARS = 64;
    unsigned char buffer[NUM_BARS];
    
    while (running) {
        size_t bytesRead = fread(buffer, 1, NUM_BARS, cavaPipe);
        if (bytesRead == NUM_BARS) {
            std::vector<float> bars(NUM_BARS);
            for (int i = 0; i < NUM_BARS; i++) {
                bars[i] = buffer[i] / 255.0f;
            }
            
            std::lock_guard<std::mutex> lock(cbMutex);
            if (callback) {
                callback(bars);
            }
        } else {
            running = false;
        }
    }
}
