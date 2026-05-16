#pragma once
#include <vector>
#include <functional>
#include <memory>

using AudioCallback = std::function<void(const std::vector<float>&)>;

class AudioCapture {
public:
    virtual ~AudioCapture() = default;
    
    virtual bool initialize() = 0;
    virtual void setCallback(AudioCallback cb) = 0;
    virtual bool start() = 0;
    virtual void stop() = 0;
    
    static std::unique_ptr<AudioCapture> create();
};
