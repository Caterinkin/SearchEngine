#include "mainwindow.h"
#include <QApplication>
#include <QFile>
#include <QDebug>
#include <QMessageBox>
#include <QDir>
#include "../logging_setup.h"

// Точка входа в программу-поисковик
int main(int argc, char* argv[])
{
    // Создание Qt-приложения с графическим интерфейсом
    QApplication app(argc, argv);

    // Установка метаданных приложения
    QApplication::setApplicationName("Поисковая система");
    QApplication::setApplicationVersion("1.0");

    qCInfo(appLog) << "Запуск поисковика";
    qCInfo(appLog) << "Версия:" << QCoreApplication::applicationVersion();
    qCInfo(appLog) << "Текущая рабочая директория:" << QDir::currentPath();

    // Определение пути к файлу базы данных
    // QCoreApplication::applicationDirPath() - путь к папке с исполняемым файлом
    // "/search.db" - относительный путь к файлу базы данных
    QString dbPath = QCoreApplication::applicationDirPath() + "/search.db";

    qCDebug(appLog) << "Путь к базе данных:" << dbPath;

    // Проверка существования файла базы данных
    if (!QFile::exists(dbPath)) {
        // Формирование подробного сообщения об ошибке
        QString errorMsg = "База данных не найдена!\n\n";
        errorMsg += "Файл: " + dbPath + "\n\n";
        errorMsg += "Текущая папка: " + QDir::currentPath() + "\n\n";
        errorMsg += "Возможные причины:\n";
        errorMsg += "1. База данных еще не создана\n";
        errorMsg += "2. Файл находится в другой папке\n";
        errorMsg += "3. Файл был удален или переименован\n\n";
        errorMsg += "Решение:\n";
        errorMsg += "1. Сначала запустите программу-индексатор\n";
        errorMsg += "2. Убедитесь, что файл search.db находится в папке с программой";

        qCCritical(appLog) << errorMsg;

        // Отображение ошибки пользователю
        // nullptr - родительское окно (нет, так как приложение еще не создано)
        QMessageBox::critical(nullptr, "Ошибка", errorMsg);

        return 1;  // Завершение программы с кодом ошибки
    }

    // Получение информации о файле базы данных
    QFileInfo dbInfo(dbPath);
    qCInfo(appLog) << "База данных найдена:";
    qCInfo(appLog) << "  Путь:" << dbPath;
    qCInfo(appLog) << "  Размер:" << dbInfo.size() << "байт";
    qCInfo(appLog) << "  Создан:" << dbInfo.birthTime().toString();
    qCInfo(appLog) << "  Изменен:" << dbInfo.lastModified().toString();

    // Создание и отображение главного окна приложения
    MainWindow window;
    window.show();  // Показ окна на экране

    qCInfo(appLog) << "Главное окно создано и отображено";

    // Запуск главного цикла обработки событий Qt
    // app.exec() блокирует выполнение до закрытия последнего окна
    int exitCode = app.exec();

    qCInfo(appLog) << "Завершение работы поисковика с кодом:" << exitCode;
    return exitCode;
}