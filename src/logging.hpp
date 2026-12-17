#ifndef LOGGING_H
#define LOGGING_H

#include <stdlib.h>
#include <time.h>
#include <chrono>
#include <fmt/format.h>
#include "fileio.hpp"

namespace logging
{
    inline void createLogDirectories()
    {
        createDirectories("data/logging");
    }

    inline auto debugLogFileName()
    {
        auto now = std::chrono::system_clock::now();
        return fmt::format("data/logging/{:%Y%m%d}_debuglog.txt", now);
    }

    inline auto logFileName()
    {
        auto now = std::chrono::system_clock::now();
        return std::format("data/logging/{:%Y%m%d}_log.txt", now);
    }


    // Debug logs are only written if the build is NOT a release build.
    inline void debuglog(const std::string& log_msg)
    {
        #ifndef NDEBUG

        auto file_path = debugLogFileName();

        std::ofstream out(file_path, std::ios::app);
        if (!out.good())
        {
            return;
        }
        out << log_msg << "\n";

        #endif
    }
}

#endif
