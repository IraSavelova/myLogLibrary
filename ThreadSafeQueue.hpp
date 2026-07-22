#pragma once

#include "myLogLibrary.hpp"
#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>
#include <string>

// Потокобезопасная очередь для асинхронной передачи сообщений между потоками
class ThreadSafeQueue
{
public:
    // Добавляет сообщение в очередь
    void push(const std::string &message, std::optional<Level> loglevel);
    // Извлекает сообщение из очереди
    bool pop(std::string &message, std::optional<Level> &level);
    // Завершает работу очереди и пробуждает ожидающие потоки
    void shutdown();

private:
    struct LogItem
    {
        std::string message;
        std::optional<Level> loglevel;
    };

    std::queue<LogItem> queue;
    std::mutex mutex_;
    std::condition_variable cv;
    bool stop = false;
};