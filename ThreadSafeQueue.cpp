#include "ThreadSafeQueue.hpp"

void ThreadSafeQueue::push(const std::string &message, std::optional<Level> loglevel)
{
    std::lock_guard<std::mutex> lock(mutex_);
    queue.push({message, loglevel});
    cv.notify_one();
}

bool ThreadSafeQueue::pop(std::string &message, std::optional<Level> &level)
{
    std::unique_lock<std::mutex> lock(mutex_);
    cv.wait(lock, [this]
            { return !queue.empty() || stop; });
    if (stop && queue.empty())
    {
        return false;
    }
    auto item = queue.front();
    queue.pop();
    message = std::move(item.message);
    level = item.loglevel;
    return true;
}

void ThreadSafeQueue::shutdown()
{
    std::lock_guard<std::mutex> lock(mutex_);
    stop = true;
    cv.notify_all();
}
