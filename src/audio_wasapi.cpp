#ifdef _WIN32
#include "audio_capture.h"

class WasapiAudioCapture : public AudioCapture {
public:
    WasapiAudioCapture() {}
    ~WasapiAudioCapture() override {}
    
    bool initialize() override {
        return false;
    }
    
    void setCallback(AudioCallback cb) override {
        callback = cb;
    }
    
    bool start() override {
        return false;
    }
    
    void stop() override {
    }
    
private:
    AudioCallback callback;
};

std::unique_ptr<AudioCapture> AudioCapture::create() {
    return std::make_unique<WasapiAudioCapture>();
}
#endif
