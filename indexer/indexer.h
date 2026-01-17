#ifndef INDEXER_H
#define INDEXER_H

#include <QObject>
#include <QDirIterator>
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QHash>
#include <QSettings>

#include "../common/databasemanager.h"

// Класс Indexer выполняет индексацию текстовых файлов
// Рекурсивно обходит указанные директории, парсит файлы и сохраняет данные в БД

class Indexer : public QObject
{
    Q_OBJECT

public:
    explicit Indexer(QObject* parent = nullptr);

    // Главный метод - запуск процесса индексации
    // configPath - путь к конфигурационному файлу с настройками
    bool startIndexing(const QString& configPath);

private:
    DatabaseManager* m_dbManager;        // Менеджер для работы с базой данных
    QStringList m_targetDirectories;     // Список директорий для индексации
    QStringList m_fileExtensions;        // Список расширений файлов для обработки

    // Вспомогательные методы
    bool processFile(const QString& filePath);              // Обработка одного файла
    QHash<QString, int> parseFileContent(const QString& filePath);  // Парсинг содержимого файла
    QString cleanWord(const QString& word);                 // Очистка слова (нижний регистр, обрезка)
    bool isValidWord(const QString& word);                  // Проверка валидности слова
};

#endif // INDEXER_H