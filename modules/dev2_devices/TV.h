#ifndef MSH_DEV2_TV_H
#define MSH_DEV2_TV_H

#include "Device.h"

class TV : public Device {
protected:
    std::string brand_;
    int volume_;
    int channel_;

public:
    TV(const std::string& name,
       const std::string& brand,
       int volume = 20,
       int channel = 1);
    TV(const TV& other);
    TV& operator=(const TV& other);
    virtual ~TV();

    std::string getBrand() const;
    int getVolume() const;
    void setVolume(int volume);
    int getChannel() const;
    void setChannel(int channel);

    virtual std::string getStatusString() const;
    virtual IDevice* clone() const = 0;
};

#endif // MSH_DEV2_TV_H
