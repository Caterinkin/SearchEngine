# Файл проекта для индексатора (Qt Creator)

# Подключаемые модули Qt
QT += core sql          # core - базовые классы, sql - работа с базами данных
QT -= gui               # Отключаем графический интерфейс (консольное приложение)

# Настройки сборки
CONFIG += c++17 console # Используем C++17 и создаем консольное приложение
CONFIG -= app_bundle    # Отключаем создание бандла (актуально для macOS)

# Имя исполняемого файла и тип проекта
TARGET = indexer        # Имя выходного исполняемого файла
TEMPLATE = app          # Тип проекта: приложение

# Исходные файлы
SOURCES += main.cpp \
           indexer.cpp \
           ../common/databasemanager.cpp \
           ../logging_setup.cpp

# Заголовочные файлы
HEADERS += indexer.h \
           ../common/databasemanager.h \
           ../logging_setup.h

# Дополнительные пути для поиска заголовочных файлов
INCLUDEPATH += ../common

# Путь для выходного файла (где будет создан indexer.exe)
DESTDIR = ../bin

# Включение контекста в сообщения логов (файл:строка:функция)
DEFINES += QT_MESSAGELOGCONTEXT

# Настройки для Windows (MinGW)
win32 {
      }