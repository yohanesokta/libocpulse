#pragma once
#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <mutex>
#include <functional>
#include <cstdio>

using AudioCallback = std::function<void(const std::vector<float>&)>;

class CavaWrapper {
public:
    CavaWrapper();
    ~CavaWrapper();
    
    bool start();
    void stop();
    
    void setCallback(AudioCallback cb);
    
private:
    void captureLoop();
    std::string createTempConfig();
    
    std::string configPath;
    FILE* cavaPipe;
    std::thread captureThread;
    std::atomic<bool> running;
    AudioCallback callback;
    std::mutex cbMutex;
};
