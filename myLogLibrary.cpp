#include "myLogLibrary.hpp"

Level string_to_level(const std::string &s)
{
    if (s == "INFO")
        return Level::INFO;
    if (s == "WARN")
        return Level::WARN;
    if (s == "ERROR")
        return Level::ERROR;
    throw std::invalid_argument("Неизвестный уровень: " + s);
}

Log::Log(const std::string &log_name, Level log_level)
    : Log(log_name)
{
    currentLevel = log_level;
}

Log::Log(const std::string &log_name)
    : out(log_name), filename(log_name), currentLevel(Level::INFO)
{
    if (!out.is_open())
    {
        throw std::runtime_error("cannot open log file: " + log_name);
    }
    std::cout << filename << " :new log file" << std::endl;
}

bool Log::log(const std::string &text_message, Level level)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (level < currentLevel)
    {
        return false;
    }
    auto now = std::chrono::system_clock::now();
    auto sec = std::chrono::floor<std::chrono::seconds>(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - sec);
    auto now_c = std::chrono::system_clock::to_time_t(sec);

    std::tm tm;
    localtime_r(&now_c, &tm);
    out << std::put_time(&tm, "%Y-%m-%d %H:%M:%S")
        << '.' << std::setfill('0') << std::setw(3) << ms.count()
        << " [" << level_to_string(level) << "] "
        << text_message << std::endl;
    if (!out.good())
    {
        throw std::runtime_error(
            "Error writing to log file: " + filename);
    }
    return true;
}

bool Log::log(const std::string &text_message)
{
    return log(text_message, currentLevel);
}

void Log::change_log_level(Level newLevel)
{
    std::lock_guard<std::mutex> lock(mutex_);
    currentLevel = newLevel;
    std::cout << filename << ": change log level" << level_to_string(newLevel) << std::endl;
}