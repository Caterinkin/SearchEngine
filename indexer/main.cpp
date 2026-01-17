#include <QCoreApplication>
#include <QCommandLineParser>
#include <QCommandLineOption>
#include <QLoggingCategory>
#include "indexer.h"
#include "../logging_setup.h"

// Точка входа в программу-индексатор
int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);  // Создание Qt-приложения (консольного)

    // Настройка фильтров логирования
    // Включаем вывод отладочных и информационных сообщений для категории indexer
    QLoggingCategory::setFilterRules("indexer.debug=true\nindexer.info=true");

    // Установка метаданных приложения
    QCoreApplication::setApplicationName("Search Engine Indexer");
    QCoreApplication::setApplicationVersion("1.0");

    qCInfo(appLog) << "Запуск индексатора поисковой системы";
    qCInfo(appLog) << "Версия:" << QCoreApplication::applicationVersion();
    qCInfo(appLog) << "Аргументы командной строки:";
    for (int i = 0; i < argc; ++i) {
        qCInfo(appLog) << "  [" << i << "]" << argv[i];
    }

    // Создание парсера аргументов командной строки
    QCommandLineParser parser;
    parser.setApplicationDescription("Индексатор поисковой системы - сканирует текстовые файлы и создает поисковый индекс");
    parser.addHelpOption();      // Добавление опции --help
    parser.addVersionOption();   // Добавление опции --version

    // Определение пользовательской опции для конфигурационного файла
    // {"c", "config"} - короткое и длинное имя опции
    // "Путь к конфигурационному файлу" - описание
    // "config" - имя параметра
    // "indexer_config.ini" - значение по умолчанию
    QCommandLineOption configOption({ "c", "config" },
        "Путь к конфигурационному файлу",
        "config",
        "indexer_config.ini");
    parser.addOption(configOption);  // Добавление опции в парсер

    // Парсинг аргументов командной строки
    parser.process(app);

    // Получение значения опции --config (или -c)
    QString configPath = parser.value(configOption);

    // Проверка указания конфигурационного файла
    if (configPath.isEmpty()) {
        qCCritical(appLog) << "Ошибка: не указан путь к конфигурационному файлу";
        qCCritical(appLog) << "Использование: indexer.exe -c <путь_к_конфигу>";
        qCCritical(appLog) << "Или: indexer.exe --config <путь_к_конфигу>";
        return 1;  // Возврат кода ошибки
    }

    qCInfo(appLog) << "Конфигурационный файл:" << configPath;

    // Создание объекта индексатора
    Indexer indexer;
    qCInfo(appLog) << "Запуск процесса индексации...";

    // Запуск индексации
    if (indexer.startIndexing(configPath)) {
        qCInfo(appLog) << "Индексация успешно завершена";
        return 0;  // Успешное завершение программы
    }

    // Если индексация завершилась с ошибкой
    qCCritical(appLog) << "Индексация завершилась с ошибкой!";
    return 1;  // Завершение с кодом ошибки
}