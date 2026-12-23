/**
 * @file test_main.cpp
 * @brief Standalone test of Developer 3 module (Modes & States).
 *
 * Uses MockDevice / MockLogger so the module can be tested without
 * the other developers' code. Covers MSH Scenario steps 17-24 plus
 * unit tests for each LLR. Output messages are printed HERE (the
 * module classes never print), like Dev 1's Controller will do.
 */
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "common/Types.h"
#include "common/IDevice.h"
#include "common/ILogger.h"
#include "dev3/ModeManager.h"
#include "dev3/ModeStrategies.h"
#include "dev3/StateManager.h"
#include "dev3/SystemStates.h"
#include "dev3/StateHistory.h"

// ---------------------------------------------------------------- test helpers
static int g_pass = 0;
static int g_fail = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) {                                                          \
            ++g_pass;                                                        \
        } else {                                                             \
            ++g_fail;                                                        \
            std::cout << "  [FAIL] " << __FILE__ << ":" << __LINE__          \
                      << "  " << #cond << std::endl;                         \
        }                                                                    \
    } while (0)

static void section(const std::string& title)
{
    std::cout << "\n=== " << title << " ===" << std::endl;
}

// ---------------------------------------------------------------- mocks
class MockDevice : public IDevice {
public:
    MockDevice(int id, const std::string& name, DeviceType type, bool critical, bool on)
        : m_id(id), m_name(name), m_type(type), m_critical(critical),
          m_on(on), m_active(true), m_powerOnCalls(0), m_powerOffCalls(0) {}

    virtual int getId() const { return m_id; }
    virtual void setId(int id) { m_id = id; }
    virtual std::string getName() const { return m_name; }
    virtual DeviceType getType() const { return m_type; }
    virtual void powerOn() { m_on = true; ++m_powerOnCalls; }
    virtual void powerOff()
    {
        ++m_powerOffCalls;
        if (!m_critical) {
            m_on = false;
        }
    }
    virtual bool isPoweredOn() const { return m_on; }
    virtual bool isActive() const { return m_active; }
    virtual void setActive(bool active) { m_active = active; }
    virtual bool isCritical() const { return m_critical; }
    virtual std::string getStatusString() const
    {
        std::ostringstream oss;
        oss << m_name << " " << m_id << " : " << (m_on ? "ON" : "OFF")
            << (m_active ? "" : " (INACTIVE)");
        return oss.str();
    }
    virtual IDevice* clone() const { return new MockDevice(*this); }

    int powerOnCalls() const { return m_powerOnCalls; }
    int powerOffCalls() const { return m_powerOffCalls; }

private:
    int m_id;
    std::string m_name;
    DeviceType m_type;
    bool m_critical;
    bool m_on;
    bool m_active;
    int m_powerOnCalls;
    int m_powerOffCalls;
};

class MockLogger : public ILogger {
public:
    virtual void log(const std::string& message) { m_messages.push_back(message); }
    std::size_t count() const { return m_messages.size(); }
    std::string last() const { return m_messages.empty() ? std::string("") : m_messages.back(); }
private:
    std::vector<std::string> m_messages;
};

// ---------------------------------------------------------------- home fixture
class Home {
public:
    Home() {}
    ~Home()
    {
        for (std::size_t i = 0; i < m_devices.size(); ++i) {
            delete m_devices[i];
        }
    }
    MockDevice* add(int id, const std::string& name, DeviceType type, bool critical, bool on)
    {
        MockDevice* d = new MockDevice(id, name, type, critical, on);
        m_devices.push_back(d);
        return d;
    }
    const std::vector<IDevice*>& devices() const { return m_devices; }

    /** True if every device of the type (active ones) has the given power. */
    bool allOfType(DeviceType type, bool on) const
    {
        bool found = false;
        for (std::size_t i = 0; i < m_devices.size(); ++i) {
            if (m_devices[i]->getType() == type && m_devices[i]->isActive()) {
                found = true;
                if (m_devices[i]->isPoweredOn() != on) {
                    return false;
                }
            }
        }
        return found;
    }

private:
    std::vector<IDevice*> m_devices;
    Home(const Home&);
    Home& operator=(const Home&);
};

/** Scenario home after step 16: Light 1..10 (6 removed), Camera 1..4, S&G detector, LG TV, Sound. */
static void buildScenarioHome(Home& home)
{
    for (int i = 1; i <= 10; ++i) {
        if (i != 6) {
            home.add(i, "Light", DEV_LIGHT, false, true);
        }
    }
    for (int i = 1; i <= 4; ++i) {
        home.add(i, "Camera", DEV_CAMERA, false, true);
    }
    home.add(1, "Smoke Detector", DEV_SMOKE_DETECTOR, true, true);
    home.add(1, "Gas Detector", DEV_GAS_DETECTOR, true, true);
    home.add(2, "LG TV", DEV_TV, false, false);
    home.add(1, "Music System", DEV_SOUND, false, false);
}

static const char* onOff(bool on) { return on ? "on" : "off"; }

/** What Dev 1's "Get Home Status" would print (simplified). */
static void printStatus(const ModeManager& mm, const StateManager& sm, const Home& home)
{
    std::cout << "Mode: " << mm.getCurrentModeName()
              << ", State: " << sm.getCurrentStateName()
              << ". Light " << onOff(home.allOfType(DEV_LIGHT, true))
              << ", Camera " << onOff(home.allOfType(DEV_CAMERA, true))
              << ", Smoke and Gas Detector "
              << onOff(home.allOfType(DEV_SMOKE_DETECTOR, true) && home.allOfType(DEV_GAS_DETECTOR, true))
              << ", TV " << onOff(home.allOfType(DEV_TV, true))
              << ", Music System " << onOff(home.allOfType(DEV_SOUND, true)) << "." << std::endl;
    std::cout << "  State list: " << sm.getHistoryString() << std::endl;
}

// ---------------------------------------------------------------- tests
static void testDefaults()
{
    section("Defaults (LLR-01, LLR-07)");
    ModeManager mm;
    StateManager sm;
    CHECK(mm.getCurrentModeType() == MODE_NORMAL);
    CHECK(mm.getCurrentModeName() == "Normal");
    CHECK(sm.getCurrentStateType() == STATE_NORMAL);
    CHECK(sm.getCurrentStateName() == "Normal");
    CHECK(sm.getHistorySize() == 1);
    CHECK(!sm.hasPreviousState());
    CHECK(!sm.hasNextState());
}

static void testModeTable()
{
    section("Mode table (LLR-02)");
    struct Row { ModeType mode; const char* name; bool light; bool tv; bool music; };
    const Row rows[] = {
        { MODE_NORMAL,  "Normal",  true,  false, false },
        { MODE_EVENING, "Evening", false, false, false },
        { MODE_PARTY,   "Party",   true,  false, true  },
        { MODE_CINEMA,  "Cinema",  false, true,  false }
    };
    for (int r = 0; r < 4; ++r) {
        Home home;
        buildScenarioHome(home);
        ModeManager mm;
        CHECK(mm.setMode(rows[r].mode, home.devices()));
        CHECK(mm.getCurrentModeType() == rows[r].mode);
        CHECK(mm.getCurrentModeName() == rows[r].name);
        CHECK(home.allOfType(DEV_LIGHT, rows[r].light));
        CHECK(home.allOfType(DEV_TV, rows[r].tv));
        CHECK(home.allOfType(DEV_SOUND, rows[r].music));
        CHECK(mm.isLightOn() == rows[r].light);
        CHECK(mm.isTvOn() == rows[r].tv);
        CHECK(mm.isMusicOn() == rows[r].music);
        // LLR-03: camera + detectors always on
        CHECK(home.allOfType(DEV_CAMERA, true));
        CHECK(home.allOfType(DEV_SMOKE_DETECTOR, true));
        CHECK(home.allOfType(DEV_GAS_DETECTOR, true));
    }
}

static void testAlwaysOnAndCritical()
{
    section("Camera/detectors forced ON, critical never off (LLR-03, LLR-04)");
    Home home;
    MockDevice* cam = home.add(1, "Camera", DEV_CAMERA, false, false);   // initially OFF
    MockDevice* smoke = home.add(1, "Smoke", DEV_SMOKE_DETECTOR, true, true);
    MockDevice* criticalLight = home.add(9, "CriticalLight", DEV_LIGHT, true, true);
    ModeManager mm;
    mm.setMode(MODE_EVENING, home.devices());
    CHECK(cam->isPoweredOn());
    CHECK(smoke->isPoweredOn());
    CHECK(smoke->powerOffCalls() == 0);
    CHECK(criticalLight->isPoweredOn());
    CHECK(criticalLight->powerOffCalls() == 0);
}

static void testInactiveAndNullSkipped()
{
    section("Inactive / NULL / Alarm skipped (LLR-05)");
    Home home;
    MockDevice* broken = home.add(2, "Light", DEV_LIGHT, false, true);
    broken->setActive(false);
    MockDevice* alarm = home.add(1, "Alarm", DEV_ALARM, true, false);
    std::vector<IDevice*> list(home.devices());
    list.push_back(NULL);
    ModeManager mm;
    CHECK(mm.setMode(MODE_EVENING, list));
    CHECK(broken->isPoweredOn());           // untouched
    CHECK(broken->powerOffCalls() == 0);
    CHECK(!alarm->isPoweredOn());           // untouched
    CHECK(alarm->powerOnCalls() == 0);
}

static void testInvalidModeAndReapply()
{
    section("Invalid mode rejected, re-apply for new devices (LLR-06)");
    Home home;
    buildScenarioHome(home);
    ModeManager mm;
    mm.setMode(MODE_PARTY, home.devices());
    CHECK(!mm.setMode(static_cast<ModeType>(42), home.devices()));
    CHECK(mm.getCurrentModeType() == MODE_PARTY);
    CHECK(ModeManager::modeTypeToString(static_cast<ModeType>(42)) == "Unknown");

    MockDevice* newTv = home.add(3, "Samsung TV", DEV_TV, false, true); // added later, ON
    CHECK(mm.applyCurrentMode(home.devices()) == 1);
    CHECK(!newTv->isPoweredOn());
    CHECK(mm.applyCurrentMode(home.devices()) == 0); // idempotent
}

static void testStateNamesAndProfiles()
{
    section("State names & profiles (LLR-08)");
    StateManager sm;
    const StateType types[] = { STATE_HIGH_PERF, STATE_LOW_POWER, STATE_SLEEP, STATE_NORMAL };
    const char* names[] = { "High Performance", "Low Power", "Sleep", "Normal" };
    for (int i = 0; i < 4; ++i) {
        CHECK(sm.setState(types[i]));
        CHECK(sm.getCurrentStateType() == types[i]);
        CHECK(sm.getCurrentStateName() == names[i]);
        CHECK(sm.getCurrentState() != NULL);
        CHECK(!sm.getCurrentState()->getDescription().empty());
        CHECK(sm.getCurrentState()->getPerformanceLevel() > 0);
    }
    CHECK(!sm.setState(STATE_NORMAL));                  // same state -> rejected
    CHECK(!sm.setState(static_cast<StateType>(-1)));    // invalid -> rejected
    CHECK(sm.getHistorySize() == 5);
}

static void testStatesDoNotTouchDevices()
{
    section("States never touch devices (LLR-09)");
    Home home;
    buildScenarioHome(home);
    ModeManager mm;
    StateManager sm;
    mm.setMode(MODE_EVENING, home.devices());
    sm.setState(STATE_HIGH_PERF);
    sm.setState(STATE_SLEEP);
    sm.restorePreviousState();
    CHECK(home.allOfType(DEV_LIGHT, false));
    CHECK(mm.getCurrentModeType() == MODE_EVENING);
}

static void testHistoryNavigation()
{
    section("Previous / Next navigation (LLR-11, LLR-12, LLR-13)");
    StateManager sm;
    CHECK(!sm.restorePreviousState());                 // nothing before Normal
    CHECK(!sm.restoreNextState());
    sm.setState(STATE_SLEEP);
    sm.setState(STATE_HIGH_PERF);
    sm.setState(STATE_LOW_POWER);                      // [N, S, H, L]
    CHECK(sm.restorePreviousState() && sm.getCurrentStateType() == STATE_HIGH_PERF);
    CHECK(sm.restorePreviousState() && sm.getCurrentStateType() == STATE_SLEEP);
    CHECK(sm.restorePreviousState() && sm.getCurrentStateType() == STATE_NORMAL);
    CHECK(!sm.restorePreviousState());
    CHECK(sm.getCurrentStateType() == STATE_NORMAL);
    CHECK(sm.restoreNextState() && sm.getCurrentStateType() == STATE_SLEEP);
    CHECK(sm.restoreNextState() && sm.getCurrentStateType() == STATE_HIGH_PERF);
    CHECK(sm.restoreNextState() && sm.getCurrentStateType() == STATE_LOW_POWER);
    CHECK(!sm.restoreNextState());
    CHECK(sm.getHistorySize() == 4);

    // New state in the middle drops the "next" branch (LLR-13)
    sm.restorePreviousState();                         // -> H, cursor 2
    sm.restorePreviousState();                         // -> S, cursor 1
    CHECK(sm.setState(STATE_NORMAL));                  // [N, S, N]
    CHECK(sm.getHistorySize() == 3);
    CHECK(!sm.hasNextState());
    CHECK(sm.getHistoryString() == "[Normal, Sleep, *Normal*]");
}

static void testCaretakerDirect()
{
    section("StateHistory caretaker (LLR-10)");
    StateHistory h;
    CHECK(h.empty());
    CHECK(!h.canGoBack());
    CHECK(!h.canGoForward());
    StateManager sm;                                   // own history checked via API
    CHECK(sm.getHistoryEntryName(0) == "Normal");
    CHECK(sm.getHistoryEntryName(99) == "");
}

static void testLogger()
{
    section("Optional ILogger (LLR-14)");
    Home home;
    buildScenarioHome(home);
    MockLogger logger;
    ModeManager mm(&logger);
    StateManager sm;
    sm.setLogger(&logger);
    mm.setMode(MODE_CINEMA, home.devices());
    CHECK(logger.last() == "Mode changed to Cinema");
    sm.setState(STATE_LOW_POWER);
    CHECK(logger.last() == "State changed to Low Power");
    sm.restorePreviousState();
    CHECK(logger.last() == "State changed to Normal");
    std::size_t before = logger.count();
    sm.restorePreviousState();                         // fails -> no log
    CHECK(logger.count() == before);

    ModeManager silent;                                 // NULL logger must be safe
    CHECK(silent.setMode(MODE_PARTY, home.devices()));
    CHECK(silent.getLogger() == NULL);
}

static void testScenario17to24()
{
    section("MSH Scenario steps 17-24");
    Home home;
    buildScenarioHome(home);
    ModeManager mm;
    StateManager sm;

    // Step 17: 6 -> P
    CHECK(mm.setMode(MODE_PARTY, home.devices()));
    std::cout << "[17] Mode changed to " << mm.getCurrentModeName() << std::endl;
    // Step 18: status
    std::cout << "[18] "; printStatus(mm, sm, home);
    CHECK(mm.getCurrentModeName() == "Party");
    CHECK(sm.getCurrentStateName() == "Normal");
    CHECK(home.allOfType(DEV_LIGHT, true));
    CHECK(home.allOfType(DEV_CAMERA, true));
    CHECK(home.allOfType(DEV_SMOKE_DETECTOR, true));
    CHECK(home.allOfType(DEV_TV, false));
    CHECK(home.allOfType(DEV_SOUND, true));

    // Step 19: 6 -> E
    CHECK(mm.setMode(MODE_EVENING, home.devices()));
    std::cout << "[19] Mode changed to " << mm.getCurrentModeName() << std::endl;
    // Step 20: status
    std::cout << "[20] "; printStatus(mm, sm, home);
    CHECK(mm.getCurrentModeName() == "Evening");
    CHECK(home.allOfType(DEV_LIGHT, false));
    CHECK(home.allOfType(DEV_CAMERA, true));
    CHECK(home.allOfType(DEV_GAS_DETECTOR, true));
    CHECK(home.allOfType(DEV_TV, false));
    CHECK(home.allOfType(DEV_SOUND, false));

    // Step 21: 7 -> S
    CHECK(sm.setState(STATE_SLEEP));
    std::cout << "[21] State changed to " << sm.getCurrentStateName()
              << "  list=" << sm.getHistoryString() << std::endl;
    CHECK(sm.getHistorySize() == 2);
    CHECK(sm.getHistoryEntryName(0) == "Normal");

    // Step 22: 7 -> H
    CHECK(sm.setState(STATE_HIGH_PERF));
    std::cout << "[22] State changed to " << sm.getCurrentStateName()
              << "  list=" << sm.getHistoryString() << std::endl;
    CHECK(sm.getCurrentStateName() == "High Performance");
    CHECK(sm.getHistoryEntryName(1) == "Sleep");

    // Step 23: 7 -> P (previous)
    CHECK(sm.restorePreviousState());
    std::cout << "[23] State changed to " << sm.getCurrentStateName()
              << "  list=" << sm.getHistoryString() << std::endl;
    CHECK(sm.getCurrentStateType() == STATE_SLEEP);
    CHECK(sm.getHistorySize() == 3);
    CHECK(sm.getHistoryEntryName(2) == "High Performance"); // still stored
    CHECK(sm.hasNextState());

    // Step 24: status
    std::cout << "[24] "; printStatus(mm, sm, home);
    CHECK(mm.getCurrentModeName() == "Evening");
    CHECK(sm.getCurrentStateName() == "Sleep");
    CHECK(home.allOfType(DEV_LIGHT, false));
    CHECK(home.allOfType(DEV_CAMERA, true));
    CHECK(home.allOfType(DEV_SMOKE_DETECTOR, true));
    CHECK(home.allOfType(DEV_TV, false));
    CHECK(home.allOfType(DEV_SOUND, false));
}

int main()
{
    std::cout << "Developer 3 - Modes & States module test (C++98)" << std::endl;

    testDefaults();
    testModeTable();
    testAlwaysOnAndCritical();
    testInactiveAndNullSkipped();
    testInvalidModeAndReapply();
    testStateNamesAndProfiles();
    testStatesDoNotTouchDevices();
    testHistoryNavigation();
    testCaretakerDirect();
    testLogger();
    testScenario17to24();

    std::cout << "\nRESULT: " << g_pass << " passed, " << g_fail << " failed" << std::endl;
    return g_fail == 0 ? 0 : 1;
}
