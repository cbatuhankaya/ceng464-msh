#include "dev1/FileLogger.h"
#include "dev1/MenuController.h"
#include "dev1/MSHFacade.h"
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static int g_failures = 0;

static void check(bool condition, const std::string& label) {
    std::cout << (condition ? "[PASS] " : "[FAIL] ") << label << "\n";
    if (!condition) {
        ++g_failures;
    }
}

static bool has(const std::string& text, const std::string& pattern) {
    return text.find(pattern) != std::string::npos;
}

static int countOccurrences(const std::string& text, const std::string& pattern) {
    int count = 0;
    std::string::size_type pos = 0;
    while ((pos = text.find(pattern, pos)) != std::string::npos) {
        ++count;
        pos += pattern.size();
    }
    return count;
}

static std::string readAllFile(const std::string& path) {
    std::ifstream in(path.c_str());
    std::ostringstream buffer;
    buffer << in.rdbuf();
    return buffer.str();
}

// One mock implements all service interfaces and records exact call order.
class MockHome : public IHomeStatusService, public IDeviceService,
                 public IModeService, public IStateService,
                 public IShutdownService {
public:
    std::string calls;
    void showHomeStatus(std::ostream& out) {
        calls += "status;";
        out << "[MOCK] Home status displayed.\n";
    }
    void addDevice(std::istream& in, std::ostream& out) { take("add", in, out); }
    void removeDevice(std::istream& in, std::ostream& out) { take("remove", in, out); }
    void powerOnDevice(std::istream& in, std::ostream& out) { take("on", in, out); }
    void powerOffDevice(std::istream& in, std::ostream& out) { take("off", in, out); }
    void changeMode(std::istream& in, std::ostream& out) { take("mode", in, out); }
    void changeState(std::istream& in, std::ostream& out) { take("state", in, out); }
    void shutdown() { calls += "shutdown;"; }
private:
    void take(const std::string& name, std::istream& in, std::ostream& out) {
        std::string answer;
        std::getline(in, answer);
        calls += name + ":" + answer + ";";
        out << "[MOCK] " << name << " (" << answer << ").\n";
    }
};

class SpyLogger : public ILogger {
public:
    std::vector<std::string> entries;
    void log(const std::string& message) {
        entries.push_back(message);
    }
};

int main() {
    const std::string logPath = "dev1_test.log";
    std::remove(logPath.c_str());

    // 1. Singleton identity, ILogger polymorphism, and append/reopen/close safety.
    FileLogger& logA = FileLogger::getInstance();
    FileLogger& logB = FileLogger::getInstance();
    ILogger* loggerBase = &logA;
    check(&logA == &logB, "FileLogger returns single instance");
    check(logA.open(logPath), "log file is created");
    check(logA.isOpen() && logA.getFileName() == logPath, "logger tracks open state and filename");
    loggerBase->log("Polymorphic ILogger entry");
    logA.close();
    check(!logA.isOpen(), "close() closes the log file");
    logA.log("Should not be written while closed");
    check(logA.open(logPath), "logger reopens existing log file");
    // Reopening while already open should close prior session cleanly with shutdown entry.
    check(logA.open(logPath), "open() while open closes prior session cleanly");

    // 2. Full menu flow via setter DI: blank lines, invalid inputs, and all 10 commands.
    MockHome mock;
    MSHFacade facade;
    facade.setHomeStatusService(&mock);
    facade.setDeviceService(&mock);
    facade.setModeService(&mock);
    facade.setStateService(&mock);
    facade.setShutdownService(&mock);

    MenuController menu(facade);
    std::istringstream input(
        "\n"
        "   \t\r\n"
        "abc\n"
        "1x\n"
        "5 abc\n"
        "0\n"
        "-2\n"
        "11\n"
        "1\n"
        "2\nL\n"
        "3\nT\n"
        "4\nL\n"
        "5\nL\n"
        "6\nP\n"
        "7\nS\n"
        "8\n"
        "9\n"
        "10\n"
    );
    std::ostringstream output;
    menu.run(input, output);

    const std::string result = output.str();
    check(mock.calls == "status;add:L;remove:T;on:L;off:L;mode:P;state:S;shutdown;",
          "options 1-7 and 10 reach the right service in exact order (1x and 5 abc rejected)");
    check(countOccurrences(result, "Invalid input.") == 3, "non-numeric and trailing-char inputs rejected");
    check(countOccurrences(result, "Invalid choice.") == 3, "out-of-range inputs (0, -2, 11) rejected");
    check(countOccurrences(result, "Select (1-10) and press Enter: ") == 16,
          "blank lines skipped and menu redisplayed after every non-shutdown step");
    check(has(result, "MSH MANUAL"), "manual screen rendered");
    check(has(result, "About My Sweet Home"), "about screen rendered");
    check(has(result, "MSH is shutting down. Goodbye."), "shutdown message rendered");
    check(!logA.isOpen(), "shutdown command closes the log");

    // 3. Persistent log contents and timestamp format.
    const std::string logContent = readAllFile(logPath);
    check(countOccurrences(logContent, "MSH system started") == 3,
          "reopen appended instead of overwriting");
    check(has(logContent, "Polymorphic ILogger entry"), "polymorphic ILogger write persisted");
    check(!has(logContent, "Should not be written while closed"), "closed logger ignores writes");
    check(has(logContent, "Invalid menu input: abc"), "bad input text logged");
    check(has(logContent, "Invalid menu input: 1x"), "trailing-char input logged");
    check(has(logContent, "Out-of-range menu choice: 11"), "out-of-range choice logged");
    check(has(logContent, "Command executed: Add Device"), "command execution logged");
    check(has(logContent, "Command completed: Add Device"), "command completion logged");
    check(has(logContent, "Command executed: Shutdown"), "shutdown command logged");
    check(countOccurrences(logContent, "MSH system shutting down") == 3,
          "each open session recorded shutdown entry");
    check(logContent.size() > 21 && logContent[0] == '[' && logContent[5] == '-' &&
          logContent[8] == '-' && logContent[11] == ' ' && logContent[14] == ':' &&
          logContent[17] == ':' && logContent[20] == ']',
          "records start with [YYYY-MM-DD HH:MM:SS] timestamp");

    // 4. EOF shuts down cleanly through ShutdownCommand and custom SpyLogger.
    MockHome eofMock;
    SpyLogger eofSpy;
    MSHFacade eofFacade(&eofMock, &eofMock, &eofMock, &eofMock, &eofMock, &eofSpy);
    MenuController eofMenu(eofFacade);
    std::istringstream eofIn;
    std::ostringstream eofOut;
    eofMenu.run(eofIn, eofOut);
    check(eofMock.calls == "shutdown;", "end of input calls shutdown service cleanly");
    check(eofSpy.entries.size() == 3 &&
          eofSpy.entries[0] == "Input stream closed" &&
          eofSpy.entries[1] == "Command executed: Shutdown" &&
          eofSpy.entries[2] == "Command completed: Shutdown",
          "EOF sequence logged through injected ILogger");

    // 5. Missing (NULL) services never crash and direct Command::execute() logs.
    SpyLogger directSpy;
    MSHFacade emptyFacade;
    emptyFacade.setLogger(&directSpy);
    ManualCommand manualCmd;
    std::istringstream emptyIn;
    std::ostringstream outBuf;
    emptyFacade.addDevice(emptyIn, outBuf);
    check(has(outBuf.str(), "not connected"), "missing service reports gracefully");
    manualCmd.execute(emptyFacade, emptyIn, outBuf);
    check(directSpy.entries.size() == 1 &&
          directSpy.entries[0] == "Command executed: Manual",
          "direct Command::execute() logs through facade");

    std::remove(logPath.c_str());
    std::cout << (g_failures == 0 ? "All Dev1 tests passed.\n" : "Dev1 tests FAILED.\n");
    return g_failures == 0 ? 0 : 1;
}
