/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QTabWidget *tabWidget;
    QWidget *searchTab;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *searchInput;
    QPushButton *searchButton;
    QListWidget *resultsList;
    QLabel *statusLabel;
    QWidget *statsTab;
    QVBoxLayout *verticalLayout_3;
    QPushButton *refreshButton;
    QTableWidget *wordsTable;
    QListWidget *docsList;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(900, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        searchTab = new QWidget();
        searchTab->setObjectName("searchTab");
        verticalLayout_2 = new QVBoxLayout(searchTab);
        verticalLayout_2->setObjectName("verticalLayout_2");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(searchTab);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        searchInput = new QLineEdit(searchTab);
        searchInput->setObjectName("searchInput");

        horizontalLayout->addWidget(searchInput);

        searchButton = new QPushButton(searchTab);
        searchButton->setObjectName("searchButton");

        horizontalLayout->addWidget(searchButton);


        verticalLayout_2->addLayout(horizontalLayout);

        resultsList = new QListWidget(searchTab);
        resultsList->setObjectName("resultsList");

        verticalLayout_2->addWidget(resultsList);

        statusLabel = new QLabel(searchTab);
        statusLabel->setObjectName("statusLabel");

        verticalLayout_2->addWidget(statusLabel);

        tabWidget->addTab(searchTab, QString());
        statsTab = new QWidget();
        statsTab->setObjectName("statsTab");
        verticalLayout_3 = new QVBoxLayout(statsTab);
        verticalLayout_3->setObjectName("verticalLayout_3");
        refreshButton = new QPushButton(statsTab);
        refreshButton->setObjectName("refreshButton");

        verticalLayout_3->addWidget(refreshButton);

        wordsTable = new QTableWidget(statsTab);
        if (wordsTable->columnCount() < 2)
            wordsTable->setColumnCount(2);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        wordsTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        wordsTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        wordsTable->setObjectName("wordsTable");

        verticalLayout_3->addWidget(wordsTable);

        docsList = new QListWidget(statsTab);
        docsList->setObjectName("docsList");

        verticalLayout_3->addWidget(docsList);

        tabWidget->addTab(statsTab, QString());

        verticalLayout->addWidget(tabWidget);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272\320\276\320\262\320\260\321\217 \321\201\320\270\321\201\321\202\320\265\320\274\320\260", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\277\321\200\320\276\321\201:", nullptr));
        searchInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \321\201\320\273\320\276\320\262\320\260 \321\207\320\265\321\200\320\265\320\267 \320\277\321\200\320\276\320\261\320\265\320\273 (\320\274\320\260\320\272\321\201\320\270\320\274\321\203\320\274 4 \321\201\320\273\320\276\320\262\320\260)", nullptr));
        searchButton->setText(QCoreApplication::translate("MainWindow", "\320\230\321\201\320\272\320\260\321\202\321\214", nullptr));
        statusLabel->setText(QCoreApplication::translate("MainWindow", "\320\223\320\276\321\202\320\276\320\262", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(searchTab), QCoreApplication::translate("MainWindow", "Page", nullptr));
        refreshButton->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\320\275\320\276\320\262\320\270\321\202\321\214 \321\201\321\202\320\260\321\202\320\270\321\201\321\202\320\270\320\272\321\203", nullptr));
        QTableWidgetItem *___qtablewidgetitem = wordsTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "\320\241\320\273\320\276\320\262\320\276", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = wordsTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\272\321\203\320\274\320\265\320\275\321\202\320\276\320\262", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(statsTab), QCoreApplication::translate("MainWindow", "Page", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
