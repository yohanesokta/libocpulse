#ifdef __linux__
#include "audio_capture.h"
#include <pulse/simple.h>
#include <pulse/error.h>
#include <thread>
#include <atomic>
#include <iostream>
#include <cstdio>
#include <string>

class PulseAudioCapture : public AudioCapture {
public:
    PulseAudioCapture() : pa(nullptr), running(false) {}
    
    ~PulseAudioCapture() override {
        stop();
        if (pa) {
            pa_simple_free(pa);
            pa = nullptr;
        }
    }
    
    bool initialize() override {
        pa_sample_spec ss;
        ss.format = PA_SAMPLE_FLOAT32LE;
        ss.rate = 44100;
        ss.channels = 1;
        
        std::string monitorDev = "";
        FILE* pipe = popen("pactl get-default-sink", "r");
        if (pipe) {
            char buffer[256];
            if (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
                std::string sinkName = buffer;
                if (!sinkName.empty() && sinkName.back() == '\n') {
                    sinkName.pop_back();
                }
                monitorDev = sinkName + ".monitor";
            }
            pclose(pipe);
        }
        
        const char* devName = monitorDev.empty() ? nullptr : monitorDev.c_str();

        int error;
        pa = pa_simple_new(nullptr, "ocpulse-visualizer", PA_STREAM_RECORD, devName, "Audio capture", &ss, nullptr, nullptr, &error);
        
        if (!pa) {
            std::cerr << "pa_simple_new() failed: " << pa_strerror(error) << "\n";
            return false;
        }
        
        return true;
    }
    
    void setCallback(AudioCallback cb) override {
        callback = cb;
    }
    
    bool start() override {
        if (!pa) return false;
        
        running = true;
        captureThread = std::thread(&PulseAudioCapture::captureLoop, this);
        return true;
    }
    
    void stop() override {
        running = false;
        if (captureThread.joinable()) {
            captureThread.join();
        }
    }
    
private:
    void captureLoop() {
        const int BUF_SIZE = 512;
        float buffer[BUF_SIZE];
        int error;
        
        while (running) {
            if (pa_simple_read(pa, buffer, sizeof(buffer), &error) < 0) {
                std::cerr << "pa_simple_read() failed: " << pa_strerror(error) << "\n";
                running = false;
                break;
            }
            
            if (callback) {
                std::vector<float> samples(buffer, buffer + BUF_SIZE);
                callback(samples);
            }
        }
    }
    
    pa_simple* pa;
    std::atomic<bool> running;
    std::thread captureThread;
    AudioCallback callback;
};

std::unique_ptr<AudioCapture> AudioCapture::create() {
    return std::make_unique<PulseAudioCapture>();
}
#endif
