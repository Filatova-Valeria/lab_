#include "passform.h"
#include "ui_passform.h"
#include "mainwindow.h"
#include <QDir>
#include <QRandomGenerator>
#include <QPixmap>
#include <QMessageBox>

PassForm::PassForm(std::shared_ptr<Person> person, MainWindow* main_win, QWidget* parent)
    : QDialog(parent)
    , ui(new Ui::PassForm)
    , m_person(person)
    , m_main_win(main_win)
{
    ui->setupUi(this);

    QString info = m_person->get_pass_info();
    QString date = m_person->get_pass_date();

    ui->label_info->setText(info);
    ui->label_date->setText(date);

    QString image_path = get_random_image();
    QPixmap pixmap(image_path);

    if (!pixmap.isNull()) {
        ui->label_image->setPixmap(pixmap.scaled(220, 220, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        ui->label_image->setText("Изображение не найдено");
    }

    if (parent) {
        QPoint c = parent->geometry().center();
        move(c.x() - width() / 2, c.y() - height() / 2);
    }
}

PassForm::~PassForm()
{
    delete ui;
}

QString PassForm::get_random_image() {
    QStringList filters;
    filters << "*.png" << "*.jpg" << "*.jpeg";

    QDir dir(":/img_res/");
    QStringList files = dir.entryList(filters, QDir::Files);

    if (files.isEmpty()) {
        return QString("");
    }

    int random_index = QRandomGenerator::global()->bounded(files.size());
    QString file_name = files[random_index];

    return ":/img_res/" + file_name;
}

void PassForm::on_pushButton_print_clicked()
{
    QMessageBox::information(this, "Печать", "Пропуск напечатан. Человек удален из списка.");

    if (m_main_win) {
        m_main_win->remove_person(m_person);
    }

    reject();
}


void PassForm::on_pushButton_cancel_clicked()
{
    reject();
}

