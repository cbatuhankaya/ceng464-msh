#ifndef MSH_DEV2_SMOKE_DETECTOR_H
#define MSH_DEV2_SMOKE_DETECTOR_H

#include "Device.h"

class SmokeDetector : public Device {
private:
    double sensitivity_;
    bool smokeDetected_;

public:
    SmokeDetector(const std::string& name = "Smoke Detector",
                  double sensitivity = 0.75);
    SmokeDetector(const SmokeDetector& other);
    SmokeDetector& operator=(const SmokeDetector& other);
    virtual ~SmokeDetector();

    double getSensitivity() const;
    void setSensitivity(double sensitivity);

    bool isSmokeDetected() const;
    void setSmokeDetected(bool detected);

    virtual std::string getStatusString() const;
    virtual IDevice* clone() const;
};

#endif // MSH_DEV2_SMOKE_DETECTOR_H
