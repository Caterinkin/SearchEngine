-- SQL-запросы для создания базы данных
-- Выполняется один раз при первом запуске

-- Таблица документов - хранит информацию о файлах
CREATE TABLE IF NOT EXISTS documents (
    id INTEGER PRIMARY KEY AUTOINCREMENT,  -- Уникальный номер документа
    file_path TEXT UNIQUE NOT NULL,        -- Полный путь к файлу
    file_name TEXT NOT NULL,               -- Имя файла
    indexed_time TIMESTAMP DEFAULT CURRENT_TIMESTAMP  -- Когда проиндексировали
);

-- Таблица слов - все уникальные слова
CREATE TABLE IF NOT EXISTS words (
    id INTEGER PRIMARY KEY AUTOINCREMENT,  -- Уникальный номер слова
    word TEXT UNIQUE NOT NULL              -- Само слово
);

-- Таблица связей - сколько раз слово встречается в документе
CREATE TABLE IF NOT EXISTS entries (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    document_id INTEGER REFERENCES documents(id) ON DELETE CASCADE,  -- Ссылка на документ
    word_id INTEGER REFERENCES words(id) ON DELETE CASCADE,          -- Ссылка на слово
    count INTEGER NOT NULL                                           -- Количество раз
);

-- Индексы для ускорения поиска (как оглавление в книге)
CREATE INDEX IF NOT EXISTS idx_entries_document_id ON entries(document_id);
CREATE INDEX IF NOT EXISTS idx_entries_word_id ON entries(word_id);
CREATE INDEX IF NOT EXISTS idx_entries_unique ON entries(document_id, word_id);