#ifndef LOGGER_H
#define LOGGER_H

#include <Arduino.h>
#include "config.h"

// Lightweight structured serial logger controlled by ENABLE_DEBUG_SERIAL.
namespace Logger {
    void begin();
    void info(const char* tag, const char* msg);
    void info(const char* tag, const String& msg);
    void warn(const char* tag, const char* msg);
    void error(const char* tag, const char* msg);
}

#endif // LOGGER_H
