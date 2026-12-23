#ifndef MSH_DEV2_CHINA_LIGHT_H
#define MSH_DEV2_CHINA_LIGHT_H

#include <string>

// Uyumsuz ucuncu parti (Adaptee) sinif: IDevice arayuzunu uygulamaz,
// farkli konnektor (voltaj bazli acma/kapama) ve farkli birimler (lumen) kullanir.
class ChinaLight {
private:
    std::string modelLabel_;
    std::string tintCode_;
    int voltageLevel_;   // 220 = acik, 0 = kapali
    int lumens_;         // 0 - 1000 lumen (10 lumen = %1 aydinlatma)
    bool hardwareOk_;

public:
    ChinaLight(const std::string& modelLabel = "CN-LED-220V",
               const std::string& tintCode = "White",
               int lumens = 800);
    ChinaLight(const ChinaLight& other);
    ChinaLight& operator=(const ChinaLight& other);
    ~ChinaLight();

    std::string getModelLabel() const;
    void setModelLabel(const std::string& label);

    std::string getTintCode() const;
    void setTintCode(const std::string& code);

    void supplyVoltage(int volts);
    int getVoltageLevel() const;

    void setLumens(int lumens);
    int getLumens() const;

    void setHardwareFlag(bool ok);
    bool checkHardwareOk() const;

    std::string queryChinaStatus() const;
};

#endif // MSH_DEV2_CHINA_LIGHT_H
