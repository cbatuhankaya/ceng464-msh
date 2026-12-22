# Developer 2 (`modules/dev2_devices`) Dokümantasyon ve Rapor Bölümü

**Sorumlu Rol:** Developer 2 — Cihaz Altyapısı, Fabrikalar, Config Kopyalama ve Çin Işığı Adaptasyonu  
**Kapsam:** REQ5, REQ6, REQ8, REQ10 | Senaryo Adımları: 5–15 ve 28–31  
**Standart:** ISO C++98 (`-std=c++98 -Wall -Wextra -pedantic`)

---

## 1. Low-Level Requirements (LLR) — HLR Eşleştirme Tablosu

Aşağıdaki tablo Developer 2 modülüne ait **15 adet LLR** maddesini ve bunların proje dokümanındaki HLR (High-Level Requirements) karşılıklarını içerir:

| LLR ID | Low-Level Requirement (LLR) Açıklaması | İlgili HLR | İlgili Sınıf / Metot |
| :--- | :--- | :--- | :--- |
| **LLR-D2-01** | Sistemdeki tüm cihazlar ortak `IDevice` arayüzünden türeyen soyut `Device` temel sınıfını miras almalı; `id`, `name`, `type`, `poweredOn`, `active` ve `critical` alanlarını barındırmalıdır. | REQ5 | `Device` |
| **LLR-D2-02** | `Light` sınıfı `color` (renk) ve `illumination` (0–100 aralığında sıkıştırılmış aydınlatma yüzdesi) özelliklerini tutmalı ve varsayılan olarak açık (`ON`) başlamalıdır. | REQ5 | `Light` |
| **LLR-D2-03** | `Camera` sınıfı `motionDetection` (bool), `fps` (pozitif tam sayı) ve `nightVision` (bool) özelliklerini tutmalı ve varsayılan olarak açık (`ON`) başlamalıdır. | REQ5 | `Camera` |
| **LLR-D2-04** | `TV` soyut taban sınıfından `SamsungTV` (`smartHubEnabled`) ve `LGTV` (`webOsVersion`) alt sınıfları türetilmeli; TV cihazları varsayılan olarak kapalı (`OFF`) başlamalıdır. | REQ5 | `TV`, `SamsungTV`, `LGTV` |
| **LLR-D2-05** | `SoundSystem` (Music System) sınıfı `volume` (0–100) ve `source` bilgilerini tutmalı ve varsayılan olarak kapalı (`OFF`) başlamalıdır. | REQ5 | `SoundSystem` |
| **LLR-D2-06** | `SmokeDetector` ve `GasDetector` ayrı sınıflar olarak implement edilmeli, ancak `DetectorFactory` (Abstract Factory) aracılığıyla tek bir ürün ailesi olarak birlikte (`addDetectorPair`) üretilmelidir. | REQ5, REQ8 | `SmokeDetector`, `GasDetector`, `DetectorFactory`, `StandardDetectorFactory`, `IndustrialDetectorFactory` |
| **LLR-D2-07** | Detector dışındaki tüm cihazlar (`Light`, `ChinaLightAdapter`, `Camera`, `SamsungTV`, `LGTV`, `SoundSystem`) `DeviceFactory` alt sınıfları (Factory Method) ile üretilmelidir. | REQ5, REQ8 | `DeviceFactory` ve alt sınıfları |
| **LLR-D2-08** | Uyumsuz arayüze sahip üçüncü parti `ChinaLight` sınıfı (`supplyVoltage`, `getLumens`, `getTintCode`, `checkHardwareOk`), `ChinaLightAdapter` sınıfı ile `Light` / `IDevice` arayüzüne adapte edilmelidir (Senaryo 30–31). | REQ5, REQ8 | `ChinaLight`, `ChinaLightAdapter` |
| **LLR-D2-09** | `DeviceManager`, `powerOnDevice` ve `powerOffDevice` metotlarıyla cihazları açıp kapatabilmelidir; `DEV_SMOKE_DETECTOR` ve `DEV_GAS_DETECTOR` gibi `isCritical() == true` olan cihazların kapatılmasını reddetmeli, konsola uyarı yazmalı ve loglamalıdır. | REQ6 | `Device::powerOff`, `DeviceManager::powerOffDevice` |
| **LLR-D2-10** | `DeviceManager::addDevice`, eklenen her cihaza tür bazında (`std::map<DeviceType, int>`) 1'den başlayarak artan benzersiz ID atamalıdır. | REQ8 | `DeviceManager::addDevice`, `DeviceManager::getNextId` |
| **LLR-D2-11** | `DeviceManager::removeDevice` bir cihazı sistemden sildiğinde belleği `delete` ile serbest bırakmalı, ancak sayaç (`nextIds_`) değerini **asla azaltmamalıdır** (ör. Light 6 ve 2 silinince yeni eklenen Light 11 olmalıdır; TV 1 silinince yeni eklenen TV 3 olmalıdır). | REQ8 | `DeviceManager::removeDevice` |
| **LLR-D2-12** | Çoklu cihaz eklemede (ör. 10 Light veya 4 Camera) ilk cihazın yapılandırması `IDevice::clone()` (Prototype Pattern) kullanılarak sonraki cihazlara kopyalanmalı ve her klona yeni benzersiz ID atanmalıdır. | REQ10 | `IDevice::clone`, `DeviceManager::addClonedDevices` |
| **LLR-D2-13** | `ChinaLightAdapter::clone()` çağrısı içteki `ChinaLight*` nesnesini derin kopyalamalı (deep copy); klon üzerindeki renk, lümen veya voltaj değişiklikleri orijinal cihazı etkilememelidir. | REQ10 | `ChinaLightAdapter` |
| **LLR-D2-14** | `DeviceManager`, `getDevice`, `getDevicesByType` ve `getAllDevices` metotları ile diğer modüllerin (Dev 1 Menü/Status, Dev 3 Mode/State, Dev 4 Security/Detection) cihazlara polimorfik `IDevice*` üzerinden erişimini sağlamalıdır. | REQ5, REQ6, REQ8 | `DeviceManager` |
| **LLR-D2-15** | Arıza senaryolarında (Senaryo 27–28) cihazın `setActive(false)` ile `INACTIVE` durumuna alınabilmesi ve `getStatusString()` çıktısında bu durumun görünmesi desteklenmelidir. | REQ5, REQ6 | `Device::setActive`, `Device::getStatusString`, `ChinaLightAdapter::setActive` |

---

## 2. Rapor Bölümü (Design Patterns & Teknik Kararlar)

### 2.1. Kullanılan Design Pattern'lar ve Seçim Gerekçeleri

1. **Factory Method Pattern (`DeviceFactory`)**
   - **Nerede kullanıldı:** `LightFactory`, `ChinaLightFactory`, `CameraFactory`, `SamsungTVFactory`, `LGTVFactory`, `SoundSystemFactory`.
   - **Neden seçildi:** Yeni bir cihaz markası veya modeli (ör. ileride `SonyTV` veya farklı bir ışık türü) eklendiğinde istemci kodunu (`DeviceManager` veya Dev 1 menü kodu) değiştirmek yerine yalnızca yeni bir fabrika alt sınıfı eklemek yeterlidir (Open/Closed Principle). Ayrıca `TV` taban sınıfından türeyen `SamsungTV` ve `LGTV` gibi marka varyantlarının üretim detayları tek merkezden soyutlanır.

2. **Abstract Factory Pattern (`DetectorFactory`)**
   - **Nerede kullanıldı:** `DetectorFactory`, `StandardDetectorFactory`, `IndustrialDetectorFactory` → `SmokeDetector` ve `GasDetector`.
   - **Neden seçildi:** Proje şartnamesinde (Bölüm 2.4) duman ve gaz dedektörlerinin **ayrı sınıflar olarak implement edilmesi** fakat **birlikte ürün ailesi (product family)** halinde üretilmesi açıkça istenmiştir. Abstract Factory sayesinde hem standart ev tipi (`StandardDetectorFactory`) hem de yüksek hassasiyetli endüstriyel tip (`IndustrialDetectorFactory`) dedektör çiftleri uyumlu bir aile olarak tek çağrıyla (`addDetectorPair`) üretilir.

3. **Prototype Pattern (`clone()`)**
   - **Nerede kullanıldı:** `IDevice::clone()` ve tüm somut cihaz sınıfları (`Light`, `ChinaLightAdapter`, `Camera`, `SamsungTV`, `LGTV`, `SoundSystem`, `SmokeDetector`, `GasDetector`) + `DeviceManager::addClonedDevices`.
   - **Neden seçildi:** Senaryo 5–8'de kullanıcı 10 adet `Light` veya 4 adet `Camera` eklerken tüm parametreleri tekrar tekrar girmek yerine ilk cihazın ayarlarını kopyalar (REQ10). `clone()` sayesinde `DeviceManager`, nesnenin somut sınıfını bilmeden polimorfik kopya üretir. `Device` kopya yapıcısı `id_` değerini bilerek `0` yapar ki `DeviceManager` her kopyaya benzersiz yeni ID atayabilsin.

4. **Adapter Pattern — Object Adapter (`ChinaLightAdapter`)**
   - **Nerede kullanıldı:** `ChinaLight` (Adaptee) → `ChinaLightAdapter` (Adapter) → `Light` / `IDevice` (Target).
   - **Neden seçildi:** Senaryo 30'da sisteme mevcut ışıklardan farklı konnektöre sahip Çin malı bir ışık eklenir. `ChinaLight` sınıfı `IDevice` arayüzünü uygulamaz; açma/kapama için voltaj (`supplyVoltage(220)`/`0`), parlaklık için lümen (`0–1000`), renk için `tintCode` kullanır. Object Adapter yaklaşımı ile `ChinaLight` nesnesi `ChinaLightAdapter` içinde sarmalanmış (composition) ve `Light` sınıfından türetilmiştir. Böylece mevcut `Light` / `IDevice` kodlarında tek satır değişiklik yapmadan Çin ışığı sisteme 11. ışık olarak dahil edilir ve Senaryo 31'de `powerOnDevice(DEV_LIGHT, 11)` çağrısıyla 220V uygulanır.

### 2.2. Önemli Tasarım Kararları

- **Tür Bazlı Benzersiz & Tekrar Kullanılmayan ID Sayacı:**  
  Senaryo PDF'inde Light ID'leri `1..10` (6 ve 2 silinince yeni eklenen `11`), Camera ID'leri `1..4`, TV ID'leri `1, 2` (1 silinince yeni LG TV `3`) şeklinde ilerlemektedir. Bu nedenle `DeviceManager` içinde `std::map<DeviceType, int> nextIds_` tutulmuş ve `removeDevice` çağrısında sayaç hiçbir zaman azaltılmamıştır.
- **Overloaded API Tasarımı (Entegrasyon Güvenliği):**  
  Ortak sözleşmedeki tek `int id` parametreli metotlara (`removeDevice(int)`, `getDevice(int)`, `powerOnDevice(int)`, `powerOffDevice(int)`) ek olarak, menüde cihaz türü seçilerek işlem yapılan Senaryo 13, 15, 28, 29 ve 31 için `DeviceType` parametreli overload'lar (`removeDevice(DeviceType, int)` vb.) eklenmiştir.
- **Kritik Cihazların Korunması:**  
  `SmokeDetector` ve `GasDetector` kurucularında `critical_ = true` ve `poweredOn_ = true` atanır. Hem `Device::powerOff()` hem de `DeviceManager::powerOffDevice()` seviyesinde koruma mevcuttur.
- **Dependency Injection ile Opsiyonel `ILogger`:**  
  `DeviceManager`, Dev 1'in sağlayacağı `ILogger*` arayüzünü kurucudan veya `setLogger()` ile alır. Standalone testlerde `ConsoleMockLogger` verilmiş, `NULL` verilmesi durumunda da güvenli çalışacak şekilde korunmuştur.

### 2.3. C++98 Zorlukları ve Çözümleri

| Karşılaşılan C++98 Zorluğu | Uygulanan Çözüm |
| :--- | :--- |
| `nullptr` anahtar kelimesinin olmaması | Tüm pointer başlatma ve kontrollerinde `NULL` kullanıldı. |
| `std::to_string()` fonksiyonunun olmaması | `Device::intToString` / `doubleToString` ve sınıf içi durum metinlerinde `<sstream>` (`std::ostringstream`) kullanıldı. |
| Smart pointer (`unique_ptr` / `shared_ptr`) olmaması | Sahiplik `DeviceManager` ve `ChinaLightAdapter` üzerinde net tanımlandı. `DeviceManager` yıkıcısında tüm `devices_` elemanları `delete` edildi ve kopyalama **Rule of Three** ile private yapılarak engellendi (double-free koruması). `ChinaLightAdapter` ise kopya yapıcısı ve atama operatöründe `ChinaLight` nesnesini **deep copy** yaparak exception-safe biçimde günceller. |
| `override`, `final`, `auto`, `enum class` ve range-based `for` yasağı | Tüm döngüler klasik indeks veya `std::vector<IDevice*>::iterator` / `std::map<DeviceType, int>::const_iterator` ile yazıldı; sanal metotlarda `virtual` imzaları birebir eşleştirildi. |
| `std::size_t` / `int` karşılaştırma uyarıları (`-Wall -Wextra`) | Döngü sayaçları `std::size_t` ile tanımlanarak `-pedantic` dahil uyarı üretmeyecek kod yazıldı. |
| Eski MinGW 32-bit (GCC 6.3.0) ile `-std=c++98` derlerken `cwchar` / `cwctype` başlık hatası (`vfwscanf`, `iswblank`) | Bu derleyici sürümündeki bilinen `__STRICT_ANSI__` başlık uyumsuzluğu için Windows/MinGW 6.3.0 ortamında `-std=c++98 -U__STRICT_ANSI__` bayrağı kullanılır; Linux/macOS/MinGW-w64 üzerinde doğrudan `-std=c++98` sorunsuz çalışır. |

---

## 3. Standalone Derleme ve Test Komutları

### CMake ile (önerilen):
```bash
cd modules/dev2_devices
mkdir build && cd build
cmake ..
cmake --build .
ctest --output-on-failure
```

### Doğrudan `g++` ile:
```bash
g++ -std=c++98 -Wall -Wextra -pedantic \
    -I include -I modules/dev2_devices \
    modules/dev2_devices/*.cpp \
    -o test_dev2_devices
./test_dev2_devices
```

---

## 4. Önerilen Git Branch ve Commit Planı (Rapor Ekran Görüntüsü İçin)

Raporda düzenli commit geçmişi ekran görüntüsü zorunludur. `dev2-devices` branch'inde şu sırayla commit atmanız önerilir:

1. `git checkout -b dev2-devices`
2. `feat(dev2): add Device base class and Light, Camera, TV, SoundSystem classes`
3. `feat(dev2): implement ChinaLight adaptee and ChinaLightAdapter (Adapter pattern)`
4. `feat(dev2): add SmokeDetector, GasDetector and DetectorFactory (Abstract Factory)`
5. `feat(dev2): add DeviceFactory concrete creators (Factory Method pattern)`
6. `feat(dev2): implement DeviceManager with Prototype cloning and monotonic IDs`
7. `test(dev2): add standalone CMakeLists.txt and scenario 5-15, 28-31 tests`
8. `docs(dev2): add PlantUML class diagram, 15 LLRs and report section`
