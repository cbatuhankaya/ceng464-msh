#ifndef MSH_DEV2_GAS_DETECTOR_H
#define MSH_DEV2_GAS_DETECTOR_H

#include "Device.h"

class GasDetector : public Device {
private:
    double sensitivity_;
    bool gasDetected_;

public:
    GasDetector(const std::string& name = "Gas Detector",
                double sensitivity = 0.80);
    GasDetector(const GasDetector& other);
    GasDetector& operator=(const GasDetector& other);
    virtual ~GasDetector();

    double getSensitivity() const;
    void setSensitivity(double sensitivity);

    bool isGasDetected() const;
    void setGasDetected(bool detected);

    virtual std::string getStatusString() const;
    virtual IDevice* clone() const;
};

#endif // MSH_DEV2_GAS_DETECTOR_H
