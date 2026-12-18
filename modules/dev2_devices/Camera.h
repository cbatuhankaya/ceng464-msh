#ifndef MSH_DEV2_CAMERA_H
#define MSH_DEV2_CAMERA_H

#include "Device.h"

class Camera : public Device {
private:
    bool motionDetection_;
    int fps_;
    bool nightVision_;

public:
    Camera(const std::string& name = "Security Camera",
           bool motionDetection = true,
           int fps = 24,
           bool nightVision = true);
    Camera(const Camera& other);
    Camera& operator=(const Camera& other);
    virtual ~Camera();

    bool isMotionDetectionEnabled() const;
    void setMotionDetection(bool enabled);

    int getFps() const;
    void setFps(int fps);

    bool hasNightVision() const;
    void setNightVision(bool enabled);

    virtual std::string getStatusString() const;
    virtual IDevice* clone() const;
};

#endif // MSH_DEV2_CAMERA_H
