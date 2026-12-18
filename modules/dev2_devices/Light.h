#ifndef MSH_DEV2_LIGHT_H
#define MSH_DEV2_LIGHT_H

#include "Device.h"

class Light : public Device {
protected:
    std::string color_;
    int illumination_; // 0 - 100 (%)

public:
    Light(const std::string& name = "Standard Light",
          const std::string& color = "White",
          int illumination = 80);
    Light(const Light& other);
    Light& operator=(const Light& other);
    virtual ~Light();

    virtual std::string getColor() const;
    virtual void setColor(const std::string& color);
    virtual int getIllumination() const;
    virtual void setIllumination(int illumination);

    virtual std::string getStatusString() const;
    virtual IDevice* clone() const;
};

#endif // MSH_DEV2_LIGHT_H
