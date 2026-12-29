#include "logger.hpp"

#include <stdexcept>

Logger logger{"logs.txt"};

Logger::Logger(const string& filename)
: file{filename}
{
    if (!file.is_open()){
        throw std::runtime_error("Logger: Failed to open log file: " + filename);
    }
}

void Logger::log(const string& message){
    this->file << message << "\n";
}
