#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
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


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void saveNote();
    void loadNote();
    void changeTheme();

private:
    QPushButton *saveNoteBtn;
    QPushButton *loadNoteBtn;
    QPushButton *changeThemeBtn;
    QFileDialog *dialog;
    QString lightTheme;
    QString darkTheme;

    QTextEdit *display;

    QSpacerItem *spacer;
};
#endif // MAINWINDOW_H
