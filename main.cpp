#include "myLogLibrary.hpp"
#include "ThreadSafeQueue.hpp"
#include <string>
#include <optional>
#include <thread>

/*
 Функция выполняется в отдельном потоке для асинхронной записи логов

 Работает в бесконечном цикле:
 1. Извлекает сообщение из очереди
 2. Записывает его в лог (с уровнем или без)
 3. При ошибке записи перехватывает исключение и продолжает работу

 Цикл завершается, когда pop() возвращает false (после shutdown() и опустошения очереди)
 */
void logInThread(Log &logger, ThreadSafeQueue &logQueue)
{
    std::string message;
    std::optional<Level> maybeLevel;

    try
    {
        while (logQueue.pop(message, maybeLevel))
        {
            bool written;
            if (maybeLevel.has_value())
            {
                written = logger.log(message, maybeLevel.value());
            }
            else
            {
                written = logger.log(message);
            }
            /*if (!written)
            {
                std::cout << "[logInThread] Сообщение пропущено: уровень ниже текущего\n";
            }*/
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Logging error: "
                  << e.what()
                  << '\n';
    }
    // std::cout << "[logInThread] Поток завершен\n";
}

/*
argv[1] - имя файла журнала
argv[2] - уровень по умолчанию (опционально: INFO, WARN, ERROR)

Алгоритм:
1. Парсинг аргументов
2. Инициализация логгера и очереди
3. Запуск потока-воркера
4. Цикл ввода команд
5. Корректное завершение (shutdown + join)
 */
int main(int argc, char *argv[])
{
    Level defaultLevel;
    if (argc < 2)
    {
        std::cerr << "Использование: " << argv[0] << " <имя_лог_файла> [уровень]\n";
        return EXIT_FAILURE;
    }
    const std::string log_name = argv[1];
    defaultLevel = Level::INFO;
    if (argc >= 3)
    {
        try
        {
            defaultLevel = string_to_level(argv[2]);
        }
        catch (const std::exception &e)
        {
            std::cerr << "Ошибка: " << e.what() << "\n";
            std::cerr << "Используется уровень по умолчанию: INFO\n";
        }
    }
    Log logger(log_name, defaultLevel);
    ThreadSafeQueue logQueue;
    std::thread worker(logInThread, std::ref(logger), std::ref(logQueue));
    std::cout << "\n========== ЛОГГЕР ЗАПУЩЕН ==========\n";
    std::cout << "Введите сообщение для записи в журнал\n";
    std::cout << "Команды:\n";
    std::cout << "  :exit  - завершить программу\n";
    std::cout << "  :level - показать текущий уровень по умолчанию\n";
    std::cout << "  :setlevel - изменить уровень по умолчанию\n";
    std::cout << "=====================================\n\n";

    while (true)
    {
        std::string message;
        std::cout << "Сообщение> ";
        std::getline(std::cin, message);

        if (message == ":exit")
        {
            std::cout << "Завершение программы...\n";
            break;
        }

        if (message == ":level")
        {
            std::cout << "Текущий уровень по умолчанию: "
                      << level_to_string(defaultLevel) << "\n\n";
            continue;
        }
        if (message == ":setlevel")
        {
            std::cout << "Введите новый уровень (INFO/WARN/ERROR)> ";

            std::string newLevel;
            std::getline(std::cin, newLevel);

            try
            {
                defaultLevel = string_to_level(newLevel);
                logger.change_log_level(defaultLevel);

                std::cout << "Уровень по умолчанию изменён на: "
                          << level_to_string(defaultLevel)
                          << "\n\n";
            }
            catch (const std::exception &e)
            {
                std::cerr << "Ошибка: "
                          << e.what()
                          << "\n\n";
            }

            continue;
        }

        if (message.empty())
        {
            std::cout << "Сообщение не может быть пустым!\n\n";
            continue;
        }

        std::cout << "Уровень (Enter для уровня по умолчанию, или INFO/WARN/ERROR)> ";
        std::string levelStr;
        std::getline(std::cin, levelStr);

        std::optional<Level> maybeLevel;

        if (levelStr.empty())
        {
            maybeLevel = std::nullopt;
            std::cout << "Будет использован уровень по умолчанию\n";
        }
        else
        {
            try
            {
                maybeLevel = string_to_level(levelStr);
                std::cout << "Установлен уровень: "
                          << level_to_string(maybeLevel.value()) << '\n';
            }
            catch (const std::exception &e)
            {
                std::cerr << "  Ошибка: " << e.what()
                          << ". Будет использован уровень по умолчанию\n";
                maybeLevel = std::nullopt;
            }
        }
        logQueue.push(message, maybeLevel);
        std::cout << "Сообщение отправлено в очередь для записи\n\n";
    }
    logQueue.shutdown();
    worker.join();
    return EXIT_SUCCESS;
}
