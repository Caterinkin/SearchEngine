#include "indexer.h"
#include "../logging_setup.h"

// Константы для проверки слов
namespace {
    const int MIN_WORD_LENGTH = 3;    // Минимальная длина слова для индексации
    const int MAX_WORD_LENGTH = 32;   // Максимальная длина слова
}

// Конструктор индексатора
Indexer::Indexer(QObject* parent) : QObject(parent)
, m_dbManager(new DatabaseManager(this))  // Создаем менеджер базы данных
{
    qCDebug(indexerLog) << "Создан объект Indexer";
}

// Главный метод - запуск процесса индексации
bool Indexer::startIndexing(const QString& configPath)
{
    qCInfo(indexerLog) << "Запуск процесса индексации с конфигом:" << configPath;

    // Проверка существования конфигурационного файла
    if (!QFile::exists(configPath)) {
        qCCritical(indexerLog) << "Конфигурационный файл не найден:" << configPath;
        qCCritical(indexerLog) << "Текущая рабочая директория:" << QDir::currentPath();
        return false;
    }

    // Загрузка конфигурации из INI-файла
    QSettings settings(configPath, QSettings::IniFormat);

    // Проверка успешности чтения конфига
    if (settings.status() != QSettings::NoError) {
        qCCritical(indexerLog) << "Ошибка чтения конфигурационного файла:" << configPath;
        return false;
    }

    // Чтение параметров из секции [Indexer]
    settings.beginGroup("Indexer");
    QString directoriesStr = settings.value("directories", "").toString();
    QString extensionsStr = settings.value("extensions", "txt").toString();
    settings.endGroup();

    // Разделение строк на списки
    // "C:\\test;D:\\docs" → ["C:\\test", "D:\\docs"]
    m_targetDirectories = directoriesStr.split(";", Qt::SkipEmptyParts);
    // "txt,md,csv" → ["txt", "md", "csv"]
    m_fileExtensions = extensionsStr.split(",", Qt::SkipEmptyParts);

    // Проверка наличия директорий для индексации
    if (m_targetDirectories.isEmpty()) {
        qCCritical(indexerLog) << "В конфигурационном файле не указаны директории для индексации!";
        return false;
    }

    qCInfo(indexerLog) << "Директории для индексации:" << m_targetDirectories;
    qCInfo(indexerLog) << "Расширения файлов:" << m_fileExtensions;

    // Инициализация подключения к базе данных
    if (!m_dbManager->initialize(configPath)) {
        qCCritical(indexerLog) << "Не удалось инициализировать подключение к базе данных";
        return false;
    }

    // Создание таблиц в базе данных (если их нет)
    if (!m_dbManager->initDatabase()) {
        qCCritical(indexerLog) << "Не удалось создать таблицы в базе данных";
        return false;
    }

    // Начало транзакции для ускорения массовой вставки данных
    if (!m_dbManager->beginTransaction()) {
        qCCritical(indexerLog) << "Ошибка начала транзакции в базе данных";
        return false;
    }

    // Статистика обработки файлов
    int totalFiles = 0;      // Всего найденных файлов
    int processedFiles = 0;  // Успешно обработанных файлов
    int failedFiles = 0;     // Файлов с ошибками обработки

    qCInfo(indexerLog) << "Начало сканирования директорий...";

    // Обход всех указанных директорий
    for (const QString& directory : m_targetDirectories) {
        QDir dir(directory);

        // Проверка существования директории
        if (!dir.exists()) {
            qCWarning(indexerLog) << "Директория не существует и будет пропущена:" << directory;
            continue;
        }

        qCInfo(indexerLog) << "Сканирование директории:" << directory;

        // Рекурсивный обход файлов в директории
        // QDirIterator::Subdirectories - обход вложенных папок
        // QDir::Files - только файлы (не директории)
        QDirIterator it(directory, QDir::Files, QDirIterator::Subdirectories);

        while (it.hasNext()) {
            QString filePath = it.next();  // Полный путь к файлу
            QString suffix = QFileInfo(filePath).suffix().toLower();  // Расширение файла в нижнем регистре

            // Проверка расширения файла (входит ли в список обрабатываемых)
            if (m_fileExtensions.contains(suffix)) {
                totalFiles++;  // Увеличиваем счетчик найденных файлов

                // Обработка файла
                if (processFile(filePath)) {
                    processedFiles++;  // Успешно обработан

                    // Вывод прогресса каждые 10 обработанных файлов
                    if (processedFiles % 10 == 0) {
                        qCInfo(indexerLog) << "Прогресс: обработано" << processedFiles << "файлов...";
                    }
                }
                else {
                    failedFiles++;  // Ошибка обработки
                    qCWarning(indexerLog) << "Ошибка обработки файла:" << filePath;
                }
            }
        }
    }

    // Фиксация всех изменений в базе данных
    if (!m_dbManager->commitTransaction()) {
        qCCritical(indexerLog) << "Ошибка фиксации транзакции в базе данных";
        m_dbManager->rollbackTransaction();  // Откат изменений при ошибке
        return false;
    }

    // Вывод итоговой статистики
    qCInfo(indexerLog) << "========================================";
    qCInfo(indexerLog) << "ИНДЕКСАЦИЯ ЗАВЕРШЕНА УСПЕШНО!";
    qCInfo(indexerLog) << "Всего найдено файлов: " << totalFiles;
    qCInfo(indexerLog) << "Успешно обработано:   " << processedFiles;
    qCInfo(indexerLog) << "Не удалось обработать:" << failedFiles;
    qCInfo(indexerLog) << "========================================";

    return true;
}

// Обработка одного текстового файла
bool Indexer::processFile(const QString& filePath)
{
    qCDebug(indexerLog) << "Обработка файла:" << filePath;

    try {
        QFileInfo fileInfo(filePath);  // Информация о файле
        QString fileName = fileInfo.fileName();  // Имя файла без пути

        // Парсинг содержимого файла - получение частотности слов
        QHash<QString, int> wordFrequencies = parseFileContent(filePath);

        // Если файл пустой или не содержит валидных слов
        if (wordFrequencies.isEmpty()) {
            qCDebug(indexerLog) << "Файл не содержит валидных слов:" << filePath;
            return false;
        }

        // Добавление документа в базу данных
        int documentId = m_dbManager->addDocument(filePath, fileName);
        if (documentId == -1) {
            qCWarning(indexerLog) << "Не удалось добавить документ в БД:" << filePath;
            return false;
        }

        qCDebug(indexerLog) << "Файл добавлен в БД с ID:" << documentId
            << ", уникальных слов:" << wordFrequencies.size();

        // Обработка всех уникальных слов из файла
        for (auto it = wordFrequencies.constBegin(); it != wordFrequencies.constEnd(); ++it) {
            QString word = it.key();      // Слово
            int frequency = it.value();   // Частота вхождения

            // Получение или создание ID слова в базе данных
            int wordId = m_dbManager->getOrCreateWordId(word);
            if (wordId == -1) {
                qCWarning(indexerLog) << "Пропуск слова из-за ошибки:" << word;
                continue;  // Пропускаем слово при ошибке
            }

            // Добавление связи между документом и словом
            if (!m_dbManager->addEntry(documentId, wordId, frequency)) {
                qCWarning(indexerLog) << "Ошибка добавления связи для слова:" << word;
            }
        }

        return true;

    }
    catch (const std::exception& e) {
        // Обработка исключений C++
        qCCritical(indexerLog) << "Исключение при обработке файла" << filePath << ":" << e.what();
        return false;
    }
    catch (...) {
        // Обработка любых других исключений
        qCCritical(indexerLog) << "Неизвестное исключение при обработке файла:" << filePath;
        return false;
    }
}

// Парсинг содержимого текстового файла и подсчет частотности слов
QHash<QString, int> Indexer::parseFileContent(const QString& filePath)
{
    QHash<QString, int> wordFrequencies;  // Хеш-таблица: слово → количество

    qCDebug(indexerLog) << "Парсинг содержимого файла:" << filePath;

    // Открытие файла для чтения
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qCWarning(indexerLog) << "Не удалось открыть файл для чтения:" << filePath
            << "Ошибка:" << file.errorString();
        return wordFrequencies;  // Возвращаем пустую таблицу
    }

    // Создание текстового потока для чтения
    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);  // Установка кодировки UTF-8

    // Регулярное выражение для очистки текста
    // [^...] - отрицание: все символы КРОМЕ указанных
    // a-zA-Z - английские буквы
    // а-яА-ЯёЁ - русские буквы (включая ё)
    // \\s - пробельные символы (пробел, табуляция и т.д.)
    QRegularExpression cleanRegex("[^a-zA-Zа-яА-ЯёЁ\\s]");

    // Чтение файла построчно
    while (!stream.atEnd()) {
        QString line = stream.readLine();  // Чтение строки

        // Очистка строки от знаков препинания и специальных символов
        QString cleanedLine = line.replace(cleanRegex, " ");

        // Разделение строки на слова по пробелам
        QStringList words = cleanedLine.split(" ", Qt::SkipEmptyParts);

        // Обработка каждого слова в строке
        for (const QString& word : words) {
            QString cleanedWord = cleanWord(word);  // Очистка слова

            // Проверка валидности слова и добавление в таблицу частот
            if (isValidWord(cleanedWord)) {
                wordFrequencies[cleanedWord]++;  // Увеличение счетчика
            }
        }
    }

    file.close();  // Закрытие файла

    qCDebug(indexerLog) << "Файл распарсен, найдено уникальных слов:" << wordFrequencies.size();
    return wordFrequencies;
}

// Очистка слова: приведение к нижнему регистру и удаление пробелов
QString Indexer::cleanWord(const QString& word)
{
    // toLower() - приведение к нижнему регистру
    // trimmed() - удаление пробелов в начале и конце
    return word.toLower().trimmed();
}

// Проверка валидности слова
bool Indexer::isValidWord(const QString& word)
{
    // Слово должно быть длиной от MIN_WORD_LENGTH до MAX_WORD_LENGTH символов
    bool isValid = word.length() >= MIN_WORD_LENGTH && word.length() <= MAX_WORD_LENGTH;

    // Логирование отбрасывания слишком коротких/длинных слов (только для отладки)
    if (!isValid) {
        qCDebug(indexerLog) << "Слово отброшено:" << word << "длина:" << word.length();
    }

    return isValid;
}