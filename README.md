# LOG ANALYZER

Хуже обычного логера. Ищет в строках уровни логирования (строго в []). Классифицирует записи и собирает статистику

## Функции

- Количество логов каждого уровня
- Общее количество логов
- Вывод логов конкретного уровня логирования

## Требования

- CMake 3.16 или новее
- Компилятор с поддержкой С++20
- Генератор сборки (например Ninja)

## Сборка

директория: корневая папка проекта (bash)
```
cmake -S . -B build && cmake --build build --target logger
```

## Запуск

директория: корневая папка проекта (bash)
```
./build/logger --help
```

## Тесты

сборка и запуск: ```cmake -S . -B build && cmake --build build --target test_logger && ./build/test_logger```

## Структура проекта

```
LogAnalyzer/
├── include/
|   └── log_analyzer.hpp
├── src/
|   ├── main.cpp
|   ├── log_analyzer.cpp
|   └── --help.txt
├── tests/
|   └── test_logger.cpp
├── logs/
|   └── sample.log
├── .gitignore
├── CMakeLists.txt
└── README.md