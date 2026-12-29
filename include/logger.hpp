#pragma once

#include "types.hpp"

#include <fstream>

class Logger{

    private:
        std::ofstream file;        

    public:
        void log(const string& message);

        Logger(const string& filename);
        Logger() = delete;
};

extern Logger logger;