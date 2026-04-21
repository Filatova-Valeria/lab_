#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QLineEdit>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class Ticket {
public:
    QString from_;
    QString to_;
    QString date_and_time_;
    QString seat_;
    bool bag_;
    bool food_;
    bool taxi_;
    bool vip_;

    Ticket(QString from, QString to, QString date_and_time, QString seat, bool bag, bool food, bool taxi, bool vip);
    void save_to_file();
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_reset_clicked();

    void on_pushButton_save_clicked();

private:
    Ui::MainWindow *ui;

    void highlight_error(QLineEdit *line, bool error);
    void clear_highlights();
};
#endif // MAINWINDOW_H
