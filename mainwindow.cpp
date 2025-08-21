#include "mainwindow.h"

#include <QWidget>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QSpacerItem>
#include <QSizePolicy>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("NoteBook");
    setFixedSize(800, 600);

    setStyleSheet("QMainWindow {background-color: #333;} QTextEdit {background-color: #444; color: white; font-size: 24px; border: 1px solid #666; border-radius: 5px;}"
                  "QMessageBox {background-color: #333; color: white;}"
                  "QLabel {color: white;} QPushButton {background-color: #555; color: white; border: 1px solid #666; padding: 5px; width: 65px; border-radius: 5px;}"
                  "QPushButton:hover {border: 3px solid #666; border-radius: 7px;}"
                  "QFileDialog {background-color: #333; color: white;} QListView, QTreeView, QTableView {background-color: #333; color: white;}"
                  "QLineEdit {background-color: #333; color: white;} QToolButton {background-color: #333; color: white;}"
                  "QFileDialog QWidget {background-color: #333; color: white;}"
                  "QFileDialog QToolBar {background-color: #333; color: white;}"
                  "QListView::item:selected, QTreeView::item:selected {background-color: #666; color: white;}"
                  "QFileDialog QWidget#preview {background-color: #454545;} QComboBox {background-color: #333; color:white;}");
    darkTheme = R"(QMainWindow {background-color: #333;} QTextEdit {background-color: #444; color: white; font-size: 24px; border: 1px solid #666; border-radius: 5px;}
                    QMessageBox {background-color: #333; color: white;} QLabel {color: white;}
                    QPushButton {background-color: #555; color: white; border: 1px solid #666; padding: 5px; width: 65px; border-radius: 5px;}
                    QPushButton:hover {border: 3px solid #666; border-radius: 7px;} QFileDialog {background-color: #333; color: white;}
                    QListView, QTreeView, QTableView {background-color: #333; color: white;} QLineEdit {background-color: #333; color: white;}
                    QToolButton {background-color: #333; color: white;} QFileDialog QWidget {background-color: #333; color: white;}
                    QFileDialog QToolBar {background-color: #333; color: white;} QListView::item:selected, QTreeView::item:selected {background-color: #666; color: white;}
                    QFileDialog QWidget#preview {background-color: #454545;} QComboBox {background-color: #333; color: white;})";
    lightTheme = R"(QMainWindow {background-color: white;} QTextEdit {background-color: white; color: black; font-size: 24px; border: 1px solid #ccc; border-radius: 5px;}
                    QMessageBox {background-color: white; color: black;} QLabel {color: black;}
                    QPushButton {background-color: #f0f0f0; color: black; border: 1px solid #ccc; padding: 5px; width: 65px; border-radius: 5px;}
                    QPushButton:hover {border: 3px solid #ccc; border-radius: 7px;} QFileDialog {background-color: white; color: black;}
                    QListView, QTreeView, QTableView {background-color: white; color: black;} QLineEdit {background-color: white; color: black;}
                    QToolButton {background-color: white; color: black;} QFileDialog QWidget {background-color: white; color: black;}
                    QFileDialog QToolBar {background-color: white; color: black;} QListView::item:selected, QTreeView::item:selected {background-color: #ccc; color: black;}
                    QFileDialog QWidget#preview {background-color: #f5f5f5;} QComboBox {background-color: white; color: black;})";

    QVBoxLayout *generalLayout = new QVBoxLayout();
    QWidget *centralWidget = new QWidget(this);
    centralWidget->setLayout(generalLayout);
    setCentralWidget(centralWidget);


    display = new QTextEdit();
    display->setFixedHeight(500);

    QHBoxLayout *buttonsLayout = new QHBoxLayout();

    saveNoteBtn = new QPushButton("  Save", centralWidget);
    loadNoteBtn = new QPushButton("↺  Load", centralWidget);
    changeThemeBtn = new QPushButton("☀ Light", centralWidget);

    buttonsLayout->addWidget(saveNoteBtn);
    buttonsLayout->addWidget(loadNoteBtn);

    spacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);
    buttonsLayout->addItem(spacer);
    buttonsLayout->addWidget(changeThemeBtn);

    generalLayout->addLayout(buttonsLayout);
    generalLayout->addWidget(display);

    dialog = new QFileDialog(this);
    dialog->setOption(QFileDialog::DontUseNativeDialog);
    connect(saveNoteBtn, &QPushButton::clicked, this, &MainWindow::saveNote);
    connect(loadNoteBtn, &QPushButton::clicked, this, &MainWindow::loadNote);
    connect(changeThemeBtn, &QPushButton::clicked, this, &MainWindow::changeTheme);
}

MainWindow::~MainWindow() {}

void MainWindow::saveNote() {
    QString fileName = dialog->getSaveFileName(this, "Save Note", "", "Text files (*.txt);;All files(*)");

    if (fileName.isEmpty()) return;
    try {
        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            throw std::runtime_error("Failed to open file");
        }
        QTextStream out(&file);
        out << display->toPlainText();
        file.close();

        QMessageBox::information(this, "Done", "File saved successfully!");

    } catch (const std::exception&e) {
        QMessageBox::critical(this, "Save error", QString("Save error:\n%1").arg(e.what()), QMessageBox::StandardButton::Ok);
    }
}

void MainWindow::loadNote() {
    QString fileName = dialog->getOpenFileName(this, "Load Note", "", "Text Files (*.txt);;All files(*)");

    if (fileName.isEmpty()) return;
    try {
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            throw std::runtime_error("Failed to open file");
        }

        QTextStream in(&file);
        in.setEncoding(QStringConverter::Utf8);
        display->setText(in.readAll());
        file.close();

        QMessageBox::information(this, "Done", "File loaded successfully!");
    }catch (const std::exception&e) {
        QMessageBox::critical(this, "Load error", QString("Load error:\n%1").arg(e.what()), QMessageBox::StandardButton::Ok);
    }
}

void MainWindow::changeTheme() {
    if (this->changeThemeBtn->text() == "☀ Light") {
        setStyleSheet(lightTheme);
        this->changeThemeBtn->setText("☾ Dark");
    } else {
        setStyleSheet(darkTheme);
        this->changeThemeBtn->setText("☀ Light");
    }
}
