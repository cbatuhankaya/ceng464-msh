#ifndef MSH_DEV2_SOUND_SYSTEM_H
#define MSH_DEV2_SOUND_SYSTEM_H

#include "Device.h"

class SoundSystem : public Device {
private:
    int volume_;
    std::string source_;

public:
    SoundSystem(const std::string& name = "Music System",
                int volume = 30,
                const std::string& source = "Bluetooth");
    SoundSystem(const SoundSystem& other);
    SoundSystem& operator=(const SoundSystem& other);
    virtual ~SoundSystem();

    int getVolume() const;
    void setVolume(int volume);

    std::string getSource() const;
    void setSource(const std::string& source);

    virtual std::string getStatusString() const;
    virtual IDevice* clone() const;
};

#endif // MSH_DEV2_SOUND_SYSTEM_H
