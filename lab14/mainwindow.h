#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QVector>
#include <memory>
#include "person.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void remove_person(std::shared_ptr<Person> person);

private slots:
    void on_tableWidget_cellDoubleClicked(int row, int column);
    void on_button_load_clicked();

private:
    Ui::MainWindow *ui;
    QVector<std::shared_ptr<Person>> persons;

    void load_from_file(const QString& filename);
    void update_table();
    void clear_persons();
    QString format_date_for_table(const Birth_date& d) const;
    bool is_rus_format(const QStringList& parts) const;
};

#endif // MAINWINDOW_H
