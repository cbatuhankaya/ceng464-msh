#ifndef MSH_DEV2_DETECTOR_FACTORY_H
#define MSH_DEV2_DETECTOR_FACTORY_H

#include <string>
#include "SmokeDetector.h"
#include "GasDetector.h"

// Abstract Factory Pattern:
// SmokeDetector ve GasDetector birbirinden ayri siniflardir ancak birlikte
// satildiklari icin tek bir urun ailesi (product family) olarak uretilirler.
class DetectorFactory {
public:
    virtual ~DetectorFactory() {}
    virtual SmokeDetector* createSmokeDetector(const std::string& name) const = 0;
    virtual GasDetector* createGasDetector(const std::string& name) const = 0;
};

class StandardDetectorFactory : public DetectorFactory {
public:
    virtual ~StandardDetectorFactory();
    virtual SmokeDetector* createSmokeDetector(const std::string& name) const;
    virtual GasDetector* createGasDetector(const std::string& name) const;
};

class IndustrialDetectorFactory : public DetectorFactory {
public:
    virtual ~IndustrialDetectorFactory();
    virtual SmokeDetector* createSmokeDetector(const std::string& name) const;
    virtual GasDetector* createGasDetector(const std::string& name) const;
};

#endif // MSH_DEV2_DETECTOR_FACTORY_H
