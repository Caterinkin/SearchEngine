# Файл проекта для поисковика (Qt Creator)

# Подключаемые модули Qt
QT += core gui sql widgets  # core - базовые классы, gui - графический интерфейс,
                            # sql - работа с базами данных, widgets - виджеты

# Настройки сборки
CONFIG += c++17            # Используем стандарт C++17
TARGET = searcher          # Имя выходного исполняемого файла
TEMPLATE = app             # Тип проекта: приложение

# Предупреждения об устаревших функциях Qt
DEFINES += QT_DEPRECATED_WARNINGS

# Исходные файлы
SOURCES += main.cpp \
           mainwindow.cpp \
           ../common/databasemanager.cpp \
           ../logging_setup.cpp

# Заголовочные файлы
HEADERS += mainwindow.h \
           ../common/databasemanager.h \
           ../logging_setup.h

# Файлы интерфейса (сгенерированные Qt Designer)
FORMS += mainwindow.ui

# Дополнительные пути для поиска заголовочных файлов
INCLUDEPATH += ../common

# Включение контекста в сообщения логов
DEFINES += QT_MESSAGELOGCONTEXT

# Настройки путей для выходных файлов в зависимости от конфигурации сборки
CONFIG(release, debug|release) {
    # Для релизной версии
    DESTDIR = ../bin/release    # Выходной файл в папку bin/release
}

CONFIG(debug, debug|release) {
    # Для отладочной версии  
    DESTDIR = ../bin/debug      # Выходной файл в папку bin/debug
}