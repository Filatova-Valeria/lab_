#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QString>
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>

Ticket::Ticket(QString from, QString to, QString date_and_time, QString seat, bool bag, bool food, bool taxi, bool vip):
    from_(from), to_(to), date_and_time_(date_and_time), seat_(seat), bag_(bag), food_(food), taxi_(taxi), vip_(vip) {}

void Ticket::save_to_file() {
    QFile file("result.txt");
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);

        out << "Откуда: " << from_ << "\n";
        out << "Куда: " << to_ << "\n";
        out << "Дата и время: " << date_and_time_ << "\n";
        out << "Место: " << seat_ << "\n";

        if (bag_) {
            out << "Доп. багаж: Да\n";
        }
        else {
            out << "Доп. багаж: Нет\n";
        }

        if (food_) {
            out << "Питание: Да\n";
        }
        else {
            out << "Питание: Нет\n";
        }

        if (taxi_) {
            out << "Такси: Да\n";
        }
        else {
            out << "Такси: Нет\n";
        }

        if (vip_) {
            out << "VIP зал: Да\n";
        }
        else {
            out << "VIP зал: Нет\n";
        }
        out << "------------------------------\n\n";
        file.close();
    }
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::highlight_error(QLineEdit *line, bool error)
{
    if (error) {
        line->setStyleSheet("background-color: red;");
    }
    else {
        line->setStyleSheet("");
    }
}

void MainWindow::clear_highlights()
{
    highlight_error(ui->lineEdit_from, false);
    highlight_error(ui->lineEdit_to, false);
    highlight_error(ui->lineEdit_date_and_time, false);
    highlight_error(ui->lineEdit_seat, false);
    ui->radioButton_yes->setStyleSheet("");
    ui->radioButton_no->setStyleSheet("");
}

void MainWindow::on_pushButton_reset_clicked()
{
    ui->lineEdit_from->clear();
    ui->lineEdit_to->clear();
    ui->lineEdit_date_and_time->clear();
    ui->lineEdit_seat->clear();

    ui->radioButton_yes->setAutoExclusive(false);
    ui->radioButton_no->setAutoExclusive(false);
    ui->radioButton_yes->setChecked(false);
    ui->radioButton_no->setChecked(false);
    ui->radioButton_yes->setAutoExclusive(true);
    ui->radioButton_no->setAutoExclusive(true);

    ui->checkBox_food->setChecked(false);
    ui->checkBox_taxi->setChecked(false);
    ui->checkBox_vip->setChecked(false);

    ui->statusbar->clearMessage();
    clear_highlights();
}


void MainWindow::on_pushButton_save_clicked()
{
    ui->statusbar->clearMessage();
    clear_highlights();

    QString from_text = ui->lineEdit_from->text().trimmed();
    QString to_text = ui->lineEdit_to->text().trimmed();
    QString date_and_time_text = ui->lineEdit_date_and_time->text().trimmed();
    QString seat_text = ui->lineEdit_seat->text().trimmed();

    if (from_text.isEmpty()) {
        highlight_error(ui->lineEdit_from, true);
        ui->statusbar->showMessage("Ошибка: поле 'Откуда' обязательно для заполнения.");
        return;
    }

    if (to_text.isEmpty()) {
        highlight_error(ui->lineEdit_to, true);
        ui->statusbar->showMessage("Ошибка: поле 'Куда' обязательно для заполнения.");
        return;
    }

    if (date_and_time_text.isEmpty()) {
        highlight_error(ui->lineEdit_date_and_time, true);
        ui->statusbar->showMessage("Ошибка: поле 'Дата и время' обязательно для заполнения.");
        return;
    }

    if (seat_text.isEmpty()) {
        highlight_error(ui->lineEdit_seat, true);
        ui->statusbar->showMessage("Ошибка: поле 'Место' обязательно для заполнения.");
        return;
    }

    if (!ui->radioButton_yes->isChecked() && !ui->radioButton_no->isChecked()) {
        ui->statusbar->showMessage("Ошибка: выберите доп. багаж (да/нет).");
        ui->radioButton_yes->setStyleSheet("color: red;");
        ui->radioButton_no->setStyleSheet("color: red;");
        return;
    }

    QRegularExpression reg_city("^[A-ZА-ЯЁ][a-zа-яё]+$");

    if (!reg_city.match(from_text).hasMatch()) {
        highlight_error(ui->lineEdit_from, true);
        ui->statusbar->showMessage("Ошибка: поле 'Откуда' заполнено неверно.");
        return;
    }

    if (!reg_city.match(to_text).hasMatch()) {
        highlight_error(ui->lineEdit_to, true);
        ui->statusbar->showMessage("Ошибка: поле 'Куда' заполнено неверно.");
        return;
    }

    QRegularExpression reg_date_and_time("^((((0[1-9]|[12][0-9]|3[01])\\.(0[13578]|1[02])\\.\\d{4})|"
                                         "((0[1-9]|[12][0-9]|30)\\.(0[469]|11)\\.\\d{4})|"
                                         "((0[1-9]|1[0-9]|2[0-8])\\.(02)\\.\\d{4}))"
                                         "/([01][0-9]|2[0-3]):[0-5][0-9])$");

    if (!reg_date_and_time.match(date_and_time_text).hasMatch()) {
        highlight_error(ui->lineEdit_date_and_time, true);
        ui->statusbar->showMessage("Ошибка: поле 'Дата и время' заполнено неверно.");
        return;
    }

    QRegularExpression reg_seat("^([1-5][A-D]|[6-9][A-F]|[12][0-9][A-F]|30[A-F])$");

    if (!reg_seat.match(seat_text).hasMatch()) {
        highlight_error(ui->lineEdit_seat, true);
        ui->statusbar->showMessage("Ошибка: поле 'Место' заполнено неверно.");
        return;
    }

    Ticket ticket(from_text, to_text, date_and_time_text, seat_text, ui->radioButton_yes->isChecked(),
             ui->checkBox_food->isChecked(), ui->checkBox_taxi->isChecked(), ui->checkBox_vip->isChecked());

    ticket.save_to_file();

    ui->statusbar->showMessage("Данные сохранены.");

}

