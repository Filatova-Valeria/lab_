#ifndef PASSFORM_H
#define PASSFORM_H

#include <QDialog>
#include <memory>
#include "person.h"

class MainWindow;

namespace Ui {
class PassForm;
}

class PassForm : public QDialog
{
    Q_OBJECT

public:
    explicit PassForm(std::shared_ptr<Person> person, MainWindow* main_win, QWidget *parent = nullptr);
    ~PassForm();

private slots:
    void on_pushButton_print_clicked();
    void on_pushButton_cancel_clicked();

private:
    Ui::PassForm *ui;
    std::shared_ptr<Person> m_person;
    MainWindow* m_main_win;
    QString get_random_image();
};

#endif // PASSFORM_H
