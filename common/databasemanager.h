#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QSettings>

// Класс DatabaseManager управляет подключением к базе данных и выполнением SQL-запросов
// Используется как индексатором, так и поисковиком для обеспечения единого доступа к данным

class DatabaseManager : public QObject
{
    Q_OBJECT  // Макрос Qt для поддержки системы сигналов и слотов

public:
    // Конструктор и деструктор
    explicit DatabaseManager(QObject* parent = nullptr);
    ~DatabaseManager();

    // Основные методы
    bool initialize(const QString& configPath);  // Инициализация подключения к БД
    bool initDatabase();                         // Создание таблиц в базе данных

    // Методы для индексатора
    int addDocument(const QString& filePath, const QString& fileName);
    int getOrCreateWordId(const QString& word);
    bool addEntry(int documentId, int wordId, int count);
    bool beginTransaction();     // Начало транзакции для группировки операций
    bool commitTransaction();    // Фиксация транзакции
    bool rollbackTransaction();  // Откат транзакции при ошибке

    // Методы для поисковика
    QVector<QPair<QString, int>> searchDocuments(const QStringList& words);
    QVector<QPair<QString, int>> getAllWords();
    QVector<QPair<QString, QString>> getDocumentsForWord(const QString& word);

private:
    QSqlDatabase m_db;           // Объект для работы с базой данных
    bool m_initialized = false;  // Флаг успешной инициализации подключения
};

#endif // DATABASEMANAGER_H