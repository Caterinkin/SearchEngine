#ifndef LOGGING_SETUP_H
#define LOGGING_SETUP_H

#include <QLoggingCategory>

// Определение категорий логирования для разных модулей приложения
// Q_DECLARE_LOGGING_CATEGORY объявляет категорию для использования в коде

Q_DECLARE_LOGGING_CATEGORY(appLog)        // Общее логирование приложения
Q_DECLARE_LOGGING_CATEGORY(dbLog)         // Логирование работы с базой данных
Q_DECLARE_LOGGING_CATEGORY(indexerLog)    // Логирование индексатора
Q_DECLARE_LOGGING_CATEGORY(uiLog)         // Логирование пользовательского интерфейса

#endif // LOGGING_SETUP_H