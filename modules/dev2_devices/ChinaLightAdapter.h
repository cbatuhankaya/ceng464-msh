#ifndef MSH_DEV2_CHINA_LIGHT_ADAPTER_H
#define MSH_DEV2_CHINA_LIGHT_ADAPTER_H

#include "Light.h"
#include "ChinaLight.h"

// Adapter Pattern (Object Adapter):
// Uyumsuz ChinaLight arayuzunu MSH'nin standart Light/IDevice arayuzune donusturur.
class ChinaLightAdapter : public Light {
private:
    ChinaLight* adaptee_;

public:
    explicit ChinaLightAdapter(ChinaLight* chinaLight);
    ChinaLightAdapter(const std::string& name,
                      const std::string& color = "WarmWhite",
                      int illumination = 80);
    ChinaLightAdapter(const ChinaLightAdapter& other);
    ChinaLightAdapter& operator=(const ChinaLightAdapter& other);
    virtual ~ChinaLightAdapter();

    virtual void powerOn();
    virtual void powerOff();
    virtual bool isPoweredOn() const;

    virtual bool isActive() const;
    virtual void setActive(bool active);

    virtual std::string getColor() const;
    virtual void setColor(const std::string& color);

    virtual int getIllumination() const;
    virtual void setIllumination(int illumination);

    virtual std::string getStatusString() const;
    virtual IDevice* clone() const;

    const ChinaLight* getAdaptee() const;
};

#endif // MSH_DEV2_CHINA_LIGHT_ADAPTER_H
