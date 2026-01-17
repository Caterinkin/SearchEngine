#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <QTableWidgetItem>
#include "../common/databasemanager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// Класс MainWindow - главное окно поисковой системы с графическим интерфейсом
// Содержит две вкладки: Поиск и Статистика
class MainWindow : public QMainWindow
{
    Q_OBJECT  // Макрос Qt для поддержки системы сигналов и слотов

public:
    // Конструктор и деструктор
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    // Слоты - методы, вызываемые в ответ на события
    void onSearchClicked();      // Нажатие кнопки "Искать" или Enter
    void onRefreshClicked();     // Нажатие кнопки "Обновить статистику"
    void onWordSelected();       // Выбор слова в таблице статистики

private:
    Ui::MainWindow* ui;          // Указатель на сгенерированный интерфейс
    DatabaseManager* dbManager;  // Менеджер для работы с базой данных

    // Вспомогательные методы
    void setupConnections();     // Настройка связей сигналов и слотов
    void initialize();           // Инициализация программы
    void showError(const QString& msg);  // Показать сообщение об ошибке

    // Константы вместо магических чисел
    static const int MIN_WORD_LENGTH = 3;    // Минимальная длина слова для поиска
    static const int MAX_SEARCH_WORDS = 4;   // Максимум слов в поисковом запросе
    static const int MAX_RESULTS = 10;       // Максимум отображаемых результатов
};

#endif // MAINWINDOW_H