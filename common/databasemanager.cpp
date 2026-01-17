#include "databasemanager.h"
#include "../logging_setup.h"

// Конструктор класса DatabaseManager
DatabaseManager::DatabaseManager(QObject* parent) : QObject(parent)
{
    qCDebug(dbLog) << "Создан объект DatabaseManager";
}

// Деструктор - закрывает соединение с базой данных при уничтожении объекта
DatabaseManager::~DatabaseManager()
{
    if (m_db.isOpen()) {
        qCDebug(dbLog) << "Закрытие соединения с базой данных";
        m_db.close();
    }
}

// Инициализация подключения к SQLite базе данных
// configPath - путь к конфигурационному файлу (для совместимости, не используется в SQLite)
bool DatabaseManager::initialize(const QString& configPath)
{
    Q_UNUSED(configPath);  // Указываем компилятору, что параметр намеренно не используется

    qCDebug(dbLog) << "Начало инициализации подключения к базе данных";

    // Создаем подключение к SQLite базе данных
    // "QSQLITE" - название драйвера SQLite в Qt
    // "main_connection" - уникальное имя соединения
    m_db = QSqlDatabase::addDatabase("QSQLITE", "main_connection");

    // Устанавливаем имя файла базы данных
    // Файл будет создан в текущей рабочей директории
    m_db.setDatabaseName("search.db");

    // Пытаемся открыть соединение с базой данных
    if (!m_db.open()) {
        qCCritical(dbLog) << "Ошибка подключения к SQLite:" << m_db.lastError().text();
        return false;
    }

    qCInfo(dbLog) << "Успешное подключение к SQLite базе данных";
    m_initialized = true;
    return true;
}

// Создание таблиц в базе данных (если они еще не существуют)
bool DatabaseManager::initDatabase()
{
    if (!m_initialized) {
        qCCritical(dbLog) << "Попытка инициализации БД без установленного подключения";
        return false;
    }

    QSqlQuery query(m_db);  // Создаем объект для выполнения SQL-запросов

    qCDebug(dbLog) << "Начало создания таблиц в базе данных";

    // Создание таблицы документов
    // INTEGER PRIMARY KEY AUTOINCREMENT - автоинкрементируемый первичный ключ
    // UNIQUE NOT NULL - уникальное значение, не может быть NULL
    // TIMESTAMP DEFAULT CURRENT_TIMESTAMP - время по умолчанию (текущее)
    if (!query.exec("CREATE TABLE IF NOT EXISTS documents ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "file_path TEXT UNIQUE NOT NULL,"
        "file_name TEXT NOT NULL,"
        "indexed_time TIMESTAMP DEFAULT CURRENT_TIMESTAMP)")) {
        qCCritical(dbLog) << "Ошибка создания таблицы documents:" << query.lastError().text();
        return false;
    }

    // Создание таблицы слов
    // Хранит уникальные слова из всех документов
    if (!query.exec("CREATE TABLE IF NOT EXISTS words ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "word TEXT UNIQUE NOT NULL)")) {
        qCCritical(dbLog) << "Ошибка создания таблицы words:" << query.lastError().text();
        return false;
    }

    // Создание таблицы связей (многие-ко-многим)
    // REFERENCES - внешние ключи для связывания таблиц
    // ON DELETE CASCADE - автоматическое удаление при удалении родительской записи
    // count - количество вхождений слова в документ
    if (!query.exec("CREATE TABLE IF NOT EXISTS entries ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "document_id INTEGER REFERENCES documents(id) ON DELETE CASCADE,"
        "word_id INTEGER REFERENCES words(id) ON DELETE CASCADE,"
        "count INTEGER NOT NULL)")) {
        qCCritical(dbLog) << "Ошибка создания таблицы entries:" << query.lastError().text();
        return false;
    }

    qCDebug(dbLog) << "Создание индексов для оптимизации запросов";

    // Список SQL-запросов для создания индексов
    // Индексы ускоряют поиск за счет создания дополнительных структур данных
    QStringList indexQueries = {
        "CREATE INDEX IF NOT EXISTS idx_entries_document_id ON entries(document_id)",
        "CREATE INDEX IF NOT EXISTS idx_entries_word_id ON entries(word_id)",
        "CREATE UNIQUE INDEX IF NOT EXISTS idx_entries_unique ON entries(document_id, word_id)"
    };

    // Выполнение запросов создания индексов
    for (const QString& indexQuery : indexQueries) {
        if (!query.exec(indexQuery)) {
            qCWarning(dbLog) << "Ошибка создания индекса:" << query.lastError().text();
        }
    }

    qCInfo(dbLog) << "SQLite база данных успешно инициализирована";
    return true;
}

// Добавление документа в базу данных
// Возвращает ID документа или -1 при ошибке
int DatabaseManager::addDocument(const QString& filePath, const QString& fileName)
{
    QSqlQuery query(m_db);

    qCDebug(dbLog) << "Добавление документа:" << fileName << "(" << filePath << ")";

    // SQL-запрос с использованием ON CONFLICT для обновления существующих записей
    // RETURNING id - возвращает ID созданной или обновленной записи
    query.prepare(
        "INSERT INTO documents (file_path, file_name) "
        "VALUES (:path, :name) "
        "ON CONFLICT (file_path) DO UPDATE SET "
        "indexed_time = CURRENT_TIMESTAMP "
        "RETURNING id"
    );

    // Привязка значений к параметрам запроса (защита от SQL-инъекций)
    query.bindValue(":path", filePath);
    query.bindValue(":name", fileName);

    if (!query.exec() || !query.next()) {
        qCCritical(dbLog) << "Ошибка при добавлении документа:" << query.lastError().text();
        return -1;
    }

    int documentId = query.value(0).toInt();
    qCDebug(dbLog) << "Документ добавлен с ID:" << documentId;
    return documentId;
}

// Получение ID слова. Если слово не существует - создает его.
int DatabaseManager::getOrCreateWordId(const QString& word)
{
    QSqlQuery query(m_db);

    qCDebug(dbLog) << "Поиск/создание слова:" << word;

    // Сначала пытаемся найти существующее слово
    query.prepare("SELECT id FROM words WHERE word = :word");
    query.bindValue(":word", word);

    if (query.exec() && query.next()) {
        int wordId = query.value(0).toInt();
        qCDebug(dbLog) << "Слово найдено, ID:" << wordId;
        return wordId;
    }

    // Если слово не найдено - создаем новое
    query.prepare("INSERT INTO words (word) VALUES (:word) RETURNING id");
    query.bindValue(":word", word);

    if (!query.exec() || !query.next()) {
        qCCritical(dbLog) << "Ошибка при добавлении слова:" << query.lastError().text();
        return -1;
    }

    int wordId = query.value(0).toInt();
    qCDebug(dbLog) << "Слово создано с ID:" << wordId;
    return wordId;
}

// Добавление связи между документом и словом с указанием частоты
bool DatabaseManager::addEntry(int documentId, int wordId, int count)
{
    QSqlQuery query(m_db);

    qCDebug(dbLog) << "Добавление связи: documentId=" << documentId
        << ", wordId=" << wordId << ", count=" << count;

    // ON CONFLICT - обновление count при существующей связи
    query.prepare(
        "INSERT INTO entries (document_id, word_id, count) "
        "VALUES (:doc, :word, :cnt) "
        "ON CONFLICT (document_id, word_id) DO UPDATE SET "
        "count = EXCLUDED.count"
    );

    query.bindValue(":doc", documentId);
    query.bindValue(":word", wordId);
    query.bindValue(":cnt", count);

    if (!query.exec()) {
        qCCritical(dbLog) << "Ошибка при добавлении связи:" << query.lastError().text();
        return false;
    }

    return true;
}

// Начало транзакции для группировки операций
bool DatabaseManager::beginTransaction()
{
    qCDebug(dbLog) << "Начало транзакции";
    return m_db.transaction();
}

// Фиксация транзакции (сохранение всех изменений)
bool DatabaseManager::commitTransaction()
{
    qCDebug(dbLog) << "Фиксация транзакции";
    return m_db.commit();
}

// Откат транзакции (отмена всех изменений)
bool DatabaseManager::rollbackTransaction()
{
    qCWarning(dbLog) << "Откат транзакции";
    return m_db.rollback();
}

// Поиск документов по списку слов с ранжированием по релевантности
QVector<QPair<QString, int>> DatabaseManager::searchDocuments(const QStringList& words)
{
    QVector<QPair<QString, int>> results;

    if (words.isEmpty()) {
        qCWarning(dbLog) << "Попытка поиска с пустым списком слов";
        return results;
    }

    QSqlQuery query(m_db);

    qCDebug(dbLog) << "Выполнение поиска по словам:" << words;

    // Создание строки с плейсхолдерами для параметризованного запроса
    // Для ["слово1", "слово2"] получим "?,?"
    QString placeholders;
    for (int i = 0; i < words.size(); ++i) {
        placeholders += "?";
        if (i < words.size() - 1) {
            placeholders += ",";
        }
    }

    // SQL-запрос для поиска документов:
    // 1. JOIN объединяет три таблицы по связям
    // 2. WHERE фильтрует по нужным словам
    // 3. GROUP BY группирует по документам
    // 4. HAVING гарантирует наличие всех слов в документе
    // 5. ORDER BY сортирует по релевантности (сумма count)
    // 6. LIMIT ограничивает количество результатов
    QString sql = QString(
        "SELECT d.file_path, d.file_name, SUM(e.count) AS relevance "
        "FROM documents d "
        "JOIN entries e ON d.id = e.document_id "
        "JOIN words w ON e.word_id = w.id "
        "WHERE w.word IN (%1) "
        "GROUP BY d.id, d.file_path, d.file_name "
        "HAVING COUNT(DISTINCT w.id) = ? "
        "ORDER BY relevance DESC "
        "LIMIT 10"
    ).arg(placeholders);

    query.prepare(sql);

    // Привязка слов из запроса
    for (const QString& word : words) {
        query.addBindValue(word);
    }

    // Привязка количества уникальных слов (должно совпадать с размером запроса)
    query.addBindValue(words.size());

    if (!query.exec()) {
        qCCritical(dbLog) << "Ошибка выполнения поискового запроса:" << query.lastError().text();
        return results;
    }

    // Сбор результатов
    while (query.next()) {
        QString filePath = query.value("file_path").toString();
        QString fileName = query.value("file_name").toString();
        int relevance = query.value("relevance").toInt();

        results.append(qMakePair(
            fileName + " (" + filePath + ")",
            relevance
        ));
    }

    qCDebug(dbLog) << "Найдено результатов:" << results.size();
    return results;
}

// Получение всех слов из базы с количеством документов, где они встречаются
QVector<QPair<QString, int>> DatabaseManager::getAllWords()
{
    QVector<QPair<QString, int>> words;
    QSqlQuery query(m_db);

    qCDebug(dbLog) << "Получение статистики по всем словам";

    // LEFT JOIN обеспечивает получение всех слов, даже если у них нет документов
    query.prepare(
        "SELECT w.word, COUNT(e.document_id) as doc_count "
        "FROM words w "
        "LEFT JOIN entries e ON w.id = e.word_id "
        "GROUP BY w.id, w.word "
        "ORDER BY doc_count DESC"
    );

    if (!query.exec()) {
        qCCritical(dbLog) << "Ошибка при получении списка слов:" << query.lastError().text();
        return words;
    }

    while (query.next()) {
        words.append(qMakePair(
            query.value("word").toString(),
            query.value("doc_count").toInt()
        ));
    }

    qCDebug(dbLog) << "Получено слов:" << words.size();
    return words;
}

// Получение документов для конкретного слова
QVector<QPair<QString, QString>> DatabaseManager::getDocumentsForWord(const QString& word)
{
    QVector<QPair<QString, QString>> documents;
    QSqlQuery query(m_db);

    qCDebug(dbLog) << "Получение документов для слова:" << word;

    query.prepare(
        "SELECT d.file_name, d.file_path "
        "FROM documents d "
        "JOIN entries e ON d.id = e.document_id "
        "JOIN words w ON e.word_id = w.id "
        "WHERE w.word = :word "
        "ORDER BY e.count DESC"
    );

    query.bindValue(":word", word);

    if (!query.exec()) {
        qCCritical(dbLog) << "Ошибка при получении документов:" << query.lastError().text();
        return documents;
    }

    while (query.next()) {
        documents.append(qMakePair(
            query.value("file_name").toString(),
            query.value("file_path").toString()
        ));
    }

    qCDebug(dbLog) << "Найдено документов:" << documents.size();
    return documents;
}