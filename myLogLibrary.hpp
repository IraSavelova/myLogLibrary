#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <stdexcept>
#include <mutex>

// Уровни важности сообщений журнала.
enum class Level
{
    INFO,
    WARN,
    ERROR
};

// Преобразование уровня важности в строку
inline const char *level_to_string(Level lvl)
{
    switch (lvl)
    {
    case Level::INFO:
        return "INFO";
    case Level::WARN:
        return "WARN";
    case Level::ERROR:
        return "ERROR";
    default:
        return "UNKNOWN";
    }
}

// Преобразование строки в уровень
Level string_to_level(const std::string &s);

// Потокобезопасный класс для записи сообщений в файл журнала
class Log
{
public:
    // Создание журнала с указанным уровнем по умолчанию.
    Log(const std::string &log_name, Level log_level);

    //Создание журнала, по умолчанию в этом конструкторе будет уровень INFO
    Log(const std::string &log_name); 

    ~Log() = default;

    // Запись сообщения с указанным уровнем.
    // Возвращает false, если сообщение не прошло проверку уровня.
    bool log(const std::string &text_message, Level level);

    //Запись сообщения с уровнем по умолчанию.
    bool log(const std::string &text_message);

    //Изменение уровня важности сообщений по умолчанию
    void change_log_level(Level newLevel);

private:
    std::ofstream out;
    std::string filename;
    Level currentLevel;
    std::mutex mutex_;
    //запрет на копирование!
    Log(const Log &) = delete;
    Log &operator=(const Log &) = delete;
};
