#include "logger.h"

namespace Logger {
    static void printLine(const char* level, const char* tag, const char* msg) {
        if (!ENABLE_DEBUG_SERIAL) {
            return;
        }
        Serial.print('[');
        Serial.print(millis());
        Serial.print("ms][");
        Serial.print(level);
        Serial.print("][");
        Serial.print(tag);
        Serial.print("] ");
        Serial.println(msg);
    }

    void begin() {
        Serial.begin(SERIAL_BAUD_RATE);
    }

    void info(const char* tag, const char* msg) {
        printLine("INFO", tag, msg);
    }

    void info(const char* tag, const String& msg) {
        printLine("INFO", tag, msg.c_str());
    }

    void warn(const char* tag, const char* msg) {
        printLine("WARN", tag, msg);
    }

    void error(const char* tag, const char* msg) {
        printLine("ERR", tag, msg);
    }
}
