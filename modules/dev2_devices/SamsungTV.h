#ifndef MSH_DEV2_SAMSUNG_TV_H
#define MSH_DEV2_SAMSUNG_TV_H

#include "TV.h"

class SamsungTV : public TV {
private:
    bool smartHubEnabled_;

public:
    SamsungTV(const std::string& name = "Samsung Smart TV",
              int volume = 20,
              int channel = 1,
              bool smartHubEnabled = true);
    SamsungTV(const SamsungTV& other);
    SamsungTV& operator=(const SamsungTV& other);
    virtual ~SamsungTV();

    bool isSmartHubEnabled() const;
    void setSmartHubEnabled(bool enabled);

    virtual std::string getStatusString() const;
    virtual IDevice* clone() const;
};

#endif // MSH_DEV2_SAMSUNG_TV_H
