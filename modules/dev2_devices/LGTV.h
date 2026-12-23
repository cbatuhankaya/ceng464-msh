#ifndef MSH_DEV2_LG_TV_H
#define MSH_DEV2_LG_TV_H

#include "TV.h"

class LGTV : public TV {
private:
    std::string webOsVersion_;

public:
    LGTV(const std::string& name = "LG TV",
         int volume = 20,
         int channel = 1,
         const std::string& webOsVersion = "webOS 23");
    LGTV(const LGTV& other);
    LGTV& operator=(const LGTV& other);
    virtual ~LGTV();

    std::string getWebOsVersion() const;
    void setWebOsVersion(const std::string& version);

    virtual std::string getStatusString() const;
    virtual IDevice* clone() const;
};

#endif // MSH_DEV2_LG_TV_H
