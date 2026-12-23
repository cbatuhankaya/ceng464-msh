#include "DetectorFactory.h"

StandardDetectorFactory::~StandardDetectorFactory() {
}

SmokeDetector* StandardDetectorFactory::createSmokeDetector(const std::string& name) const {
    return new SmokeDetector(name + " (Smoke)", 0.75);
}

GasDetector* StandardDetectorFactory::createGasDetector(const std::string& name) const {
    return new GasDetector(name + " (Gas)", 0.80);
}

IndustrialDetectorFactory::~IndustrialDetectorFactory() {
}

SmokeDetector* IndustrialDetectorFactory::createSmokeDetector(const std::string& name) const {
    return new SmokeDetector(name + " (Industrial Smoke)", 0.95);
}

GasDetector* IndustrialDetectorFactory::createGasDetector(const std::string& name) const {
    return new GasDetector(name + " (Industrial Gas)", 0.98);
}
