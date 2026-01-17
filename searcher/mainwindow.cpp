#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "../logging_setup.h"

// Инициализация статических констант класса
const int MainWindow::MIN_WORD_LENGTH;
const int MainWindow::MAX_SEARCH_WORDS;
const int MainWindow::MAX_RESULTS;

// Конструктор главного окна
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , dbManager(new DatabaseManager(this))
{
    ui->setupUi(this);  // Загрузка и настройка интерфейса из mainwindow.ui

    qCDebug(uiLog) << "Создание главного окна поисковика";

    setupConnections();  // Настройка обработчиков событий
    initialize();        // Инициализация программы
}

// Деструктор главного окна
MainWindow::~MainWindow()
{
    qCDebug(uiLog) << "Закрытие главного окна поисковика";
    delete ui;  // Освобождение памяти, занятой интерфейсом
}

// Настройка связей между сигналами виджетов и слотами класса
void MainWindow::setupConnections()
{
    qCDebug(uiLog) << "Настройка связей сигналов и слотов";

    // Связь: нажатие кнопки "Искать" → вызов слота onSearchClicked
    connect(ui->searchButton, &QPushButton::clicked,
        this, &MainWindow::onSearchClicked);

    // Связь: нажатие Enter в поле ввода → вызов слота onSearchClicked
    connect(ui->searchInput, &QLineEdit::returnPressed,
        this, &MainWindow::onSearchClicked);

    // Связь: нажатие кнопки "Обновить статистику" → вызов слота onRefreshClicked
    connect(ui->refreshButton, &QPushButton::clicked,
        this, &MainWindow::onRefreshClicked);

    // Связь: изменение выбора в таблице слов → вызов слота onWordSelected
    connect(ui->wordsTable, &QTableWidget::itemSelectionChanged,
        this, &MainWindow::onWordSelected);
}

// Инициализация программы
void MainWindow::initialize()
{
    qCDebug(uiLog) << "Инициализация поисковика";

    // Инициализация подключения к базе данных
    // Пустая строка в качестве configPath - SQLite не требует конфигурации
    if (!dbManager->initialize("")) {
        QString errorMsg = "Не удалось подключиться к базе данных!\n"
            "Убедитесь, что файл search.db находится в папке с программой.";
        showError(errorMsg);
        qCCritical(uiLog) << errorMsg;
        return;
    }

    // Загрузка начальной статистики (список всех слов)
    onRefreshClicked();

    // Установка начального статуса
    ui->statusLabel->setText("Готов к работе");
    ui->searchInput->setFocus();  // Установка фокуса на поле ввода

    qCInfo(uiLog) << "Поисковик успешно инициализирован";
}

// Обработка поискового запроса
void MainWindow::onSearchClicked()
{
    // Получение и очистка текста запроса
    QString queryText = ui->searchInput->text().trimmed();

    // Проверка на пустой запрос
    if (queryText.isEmpty()) {
        showError("Введите поисковый запрос");
        return;
    }

    qCDebug(uiLog) << "Обработка поискового запроса:" << queryText;

    // Очистка предыдущих результатов
    ui->resultsList->clear();
    ui->statusLabel->setText("Идет поиск...");

    // Разбиение запроса на отдельные слова
    // Qt::SkipEmptyParts - пропуск пустых элементов (двойные пробелы и т.д.)
    QStringList searchWords = queryText.split(" ", Qt::SkipEmptyParts);

    qCDebug(uiLog) << "Запрос разбит на" << searchWords.size() << "слов";

    // Проверка ограничения на количество слов в запросе
    if (searchWords.size() > MAX_SEARCH_WORDS) {
        QString errorMsg = QString("Пожалуйста, введите не более %1 слов").arg(MAX_SEARCH_WORDS);
        showError(errorMsg);
        ui->statusLabel->setText("Готов");
        qCWarning(uiLog) << errorMsg;
        return;
    }

    // Очистка и нормализация слов
    for (int i = 0; i < searchWords.size(); ++i) {
        // Приведение к нижнему регистру и удаление пробелов
        searchWords[i] = searchWords[i].toLower().trimmed();

        // Удаление слишком коротких слов (менее MIN_WORD_LENGTH символов)
        if (searchWords[i].length() < MIN_WORD_LENGTH) {
            qCDebug(uiLog) << "Удаление короткого слова:" << searchWords[i];
            searchWords.removeAt(i);
            --i;  // Корректировка индекса после удаления элемента
        }
    }

    // Проверка наличия валидных слов после очистки
    if (searchWords.isEmpty()) {
        QString errorMsg = QString("Нет валидных слов для поиска\n"
            "(слова должны содержать не менее %1 символов)").arg(MIN_WORD_LENGTH);
        showError(errorMsg);
        ui->statusLabel->setText("Готов");
        qCWarning(uiLog) << errorMsg;
        return;
    }

    qCInfo(uiLog) << "Выполнение поиска по словам:" << searchWords;

    // Выполнение поиска в базе данных
    QVector<QPair<QString, int>> results = dbManager->searchDocuments(searchWords);

    // Обработка и отображение результатов поиска
    if (results.isEmpty()) {
        // Если результаты не найдены
        ui->resultsList->addItem("Результаты не найдены");
        ui->statusLabel->setText("Поиск завершен");
        qCInfo(uiLog) << "Поиск завершен: результатов не найдено";
    }
    else {
        // Если результаты найдены
        // Ограничение количества отображаемых результатов
        int displayCount = qMin(results.size(), MAX_RESULTS);

        for (int i = 0; i < displayCount; ++i) {
            const auto& result = results[i];
            // Форматирование строки результата: "имя файла (путь) - релевантность: X"
            QString itemText = QString("%1 - релевантность: %2")
                .arg(result.first)
                .arg(result.second);
            ui->resultsList->addItem(itemText);
        }

        // Обновление статуса с количеством найденных результатов
        ui->statusLabel->setText(QString("Найдено %1 результатов").arg(results.size()));
        qCInfo(uiLog) << "Поиск завершен: найдено" << results.size() << "результатов";
    }
}

// Обновление статистики (списка всех слов в базе данных)
void MainWindow::onRefreshClicked()
{
    qCDebug(uiLog) << "Обновление статистики";

    // Очистка таблицы слов и списка документов
    ui->wordsTable->setRowCount(0);
    ui->docsList->clear();

    // Получение списка всех слов из базы данных
    QVector<QPair<QString, int>> words = dbManager->getAllWords();

    qCDebug(uiLog) << "Получено слов из БД:" << words.size();

    // Установка количества строк в таблице
    ui->wordsTable->setRowCount(words.size());

    // Заполнение таблицы данными
    for (int i = 0; i < words.size(); ++i) {
        const auto& word = words[i];

        // Создание элементов таблицы
        // word.first - само слово
        // word.second - количество документов, содержащих это слово
        QTableWidgetItem* wordItem = new QTableWidgetItem(word.first);
        QTableWidgetItem* countItem = new QTableWidgetItem(QString::number(word.second));

        // Установка элементов в таблицу
        ui->wordsTable->setItem(i, 0, wordItem);   // Колонка 0 - слово
        ui->wordsTable->setItem(i, 1, countItem);  // Колонка 1 - количество документов
    }

    // Автоматическая подгонка ширины колонок под содержимое
    ui->wordsTable->resizeColumnsToContents();

    qCInfo(uiLog) << "Статистика обновлена: всего слов в базе:" << words.size();
}

// Обработка выбора слова в таблице статистики
void MainWindow::onWordSelected()
{
    qCDebug(uiLog) << "Обработка выбора слова в таблице";

    // Очистка списка документов
    ui->docsList->clear();

    // Получение списка выбранных элементов таблицы
    QList<QTableWidgetItem*> selectedItems = ui->wordsTable->selectedItems();

    // Проверка наличия выбранного элемента
    if (selectedItems.isEmpty()) {
        qCDebug(uiLog) << "Нет выбранного слова";
        return;
    }

    // Получение текста выбранного слова (первый выбранный элемент)
    QString selectedWord = selectedItems.first()->text();

    qCInfo(uiLog) << "Выбрано слово:" << selectedWord;

    // Получение списка документов, содержащих выбранное слово
    QVector<QPair<QString, QString>> documents = dbManager->getDocumentsForWord(selectedWord);

    // Отображение документов
    if (documents.isEmpty()) {
        ui->docsList->addItem("Нет документов с этим словом");
        qCDebug(uiLog) << "Для слова" << selectedWord << "не найдено документов";
    }
    else {
        // Добавление документов в список
        for (const auto& doc : documents) {
            // Форматирование: "имя файла - путь к файлу"
            ui->docsList->addItem(QString("%1 - %2")
                .arg(doc.first)   // Имя файла
                .arg(doc.second)); // Путь к файлу
        }
        qCDebug(uiLog) << "Для слова" << selectedWord << "найдено" << documents.size() << "документов";
    }
}

// Показать сообщение об ошибке
void MainWindow::showError(const QString& msg)
{
    // Отображение диалогового окна с ошибкой
    QMessageBox::critical(this, "Ошибка", msg);
    qCCritical(uiLog) << "Ошибка в интерфейсе:" << msg;
}