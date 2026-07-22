CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -fPIC

LIB_NAME = libmyLogLibrary.dylib
LIB_SRC = myLogLibrary.cpp
LIB_OBJ = myLogLibrary.o

APP_NAME = logger
APP_SRC = main.cpp ThreadSafeQueue.cpp
APP_OBJ = main.o ThreadSafeQueue.o

INCLUDES = -I.

.PHONY: all library app test clean

all: library app

# Сборка динамической библиотеки
library: $(LIB_NAME)

$(LIB_NAME): $(LIB_OBJ)
	$(CXX) -dynamiclib -o $@ $^

myLogLibrary.o: myLogLibrary.cpp myLogLibrary.hpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Сборка тестового приложения
app: $(APP_NAME)

$(APP_NAME): $(APP_OBJ)
	$(CXX) -std=c++17 -o $@ $^ -L. -lmyLogLibrary

main.o: main.cpp myLogLibrary.hpp ThreadSafeQueue.hpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c main.cpp -o main.o

ThreadSafeQueue.o: ThreadSafeQueue.cpp ThreadSafeQueue.hpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c ThreadSafeQueue.cpp -o ThreadSafeQueue.o

# Запуск приложения (тест)
test: app
	DYLD_LIBRARY_PATH=. ./$(APP_NAME) test.log INFO

# Очистка временных файлов
clean:
	rm -f *.o
	rm -f $(LIB_NAME)
	rm -f $(APP_NAME)
	rm -f test.log