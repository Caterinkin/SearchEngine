#include "logging_setup.h"

// Создание и инициализация категорий логирования
// Q_LOGGING_CATEGORY определяет реализацию категории

Q_LOGGING_CATEGORY(appLog, "application")      // Категория "application"
Q_LOGGING_CATEGORY(dbLog, "database")          // Категория "database"  
Q_LOGGING_CATEGORY(indexerLog, "indexer")      // Категория "indexer"
Q_LOGGING_CATEGORY(uiLog, "ui")                // Категория "ui"