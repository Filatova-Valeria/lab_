#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "ruperson.h"
#include "amperson.h"
#include <QFile>
#include <QMessageBox>
#include <QTextStream>
#include <memory>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->tableWidget->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::clear_persons() {
    persons.clear();
}

QString MainWindow::format_date_for_table(const Birth_date& d) const {
    QString result;
    if (d.day_ < 10) {
        result += "0";
    }
    result += QString::number(d.day_) + ".";

    if (d.month_ < 10) {
        result += "0";
    }
    result += QString::number(d.month_) + ".";
    result += QString::number(d.year_);
    return result;
}

void MainWindow::load_from_file(const QString& filename) {
    QFile file(filename);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл: " + filename);
        return;
    }

    clear_persons();
    QTextStream in(&file);
    int line_num = 0;

    while (!in.atEnd()) {
        line_num++;
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts = line.split(',', Qt::KeepEmptyParts);
        for (int i = 0; i < parts.size(); ++i) {
            parts[i] = parts[i].trimmed();
        }

        if (parts.size() != 7) {
            QString message = "Строка " + QString::number(line_num) + ": неверное количество полей (должно быть 7)";
            QMessageBox::warning(this, "Ошибка", message);
            continue;
        }

        bool is_rus = is_rus_format(parts);

        try {
            if (is_rus) {
                QString last_name = parts[1];
                QString first_name = parts[2];
                QString surname = parts[3];
                int day = parts[4].toInt();
                int month = parts[5].toInt();
                int year = parts[6].toInt();

                Birth_date date(day, month, year);
                persons.append(std::make_shared<RuPerson>(last_name, first_name, surname, date));
            } else {
                QString first_name = parts[1];
                QString middle_name = parts[2];
                QString last_name = parts[3];
                int month = parts[4].toInt();
                int day = parts[5].toInt();
                int year = parts[6].toInt();

                Birth_date date(day, month, year);
                persons.append(std::make_shared<AmPerson>(last_name, first_name, middle_name, date));
            }
        } catch (const std::invalid_argument& e) {
            QMessageBox::warning(this, "Ошибка",
                                 "Строка " + QString::number(line_num) + ": некорректная дата");
        } catch (...) {
            QMessageBox::warning(this, "Ошибка",
                                 "Строка " + QString::number(line_num) + ": ошибка при создании объекта");
        }
    }

    file.close();
    update_table();
}

bool MainWindow::is_rus_format(const QStringList& parts) const {
    if (parts[3].isEmpty()) {
        return true;
    }

    int v4 = parts[4].toInt();
    if (v4 > 12) {
        return true;
    }

    int v5 = parts[5].toInt();
    if (v5 > 12) {
        return false;
    }

    QString v3 = parts[3];
    if (v3.endsWith("вич") || v3.endsWith("вна") ||
        v3.endsWith("ич") || v3.endsWith("чна") ||
        v3.endsWith("ыч") || v3.endsWith("ьна") ||
        v3.endsWith("ьевич") || v3.endsWith("ьевна")) {
        return true;
    }

    QString v1 = parts[1];
    if (v1.endsWith("ов") || v1.endsWith("ев") ||
        v1.endsWith("ин") || v1.endsWith("ова") ||
        v1.endsWith("ева") || v1.endsWith("ина") ||
        v1.endsWith("ская") || v1.endsWith("цкая") ||
        v1.endsWith("ский") || v1.endsWith("цкий") ||
        v1.endsWith("ых") || v1.endsWith("их") ||
        v1.endsWith("ая") || v1.endsWith("ой") ||
        v1.endsWith("ий") || v1.endsWith("ый")) {
        return true;
    }
    return true;
}

void MainWindow::update_table() {
    ui->tableWidget->setRowCount(persons.size());

    for (int i = 0; i < persons.size(); ++i) {
        std::shared_ptr<Person> p = persons[i];
        QString full_name = p->get_table_name();
        QStringList words = full_name.split(" ", Qt::SkipEmptyParts);
        QString c0, c1, c2;
        if (words.size() == 2) {
            c0 = words[0];
            c1 = words[1];
            c2 = "-";
        }
        else if (words.size() == 3) {
            c0 = words[0];
            c1 = words[1];
            c2 = words[2];
        }
        QString date = format_date_for_table(p->get_birth_date());

        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(c0));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(c1));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(c2));
        ui->tableWidget->setItem(i, 3, new QTableWidgetItem(date));
    }

}

void MainWindow::on_tableWidget_cellDoubleClicked(int row, int column)
{
    Q_UNUSED(column)

    if (row < 0 || row >= persons.size()) {
        return;
    }

    persons[row]->Craft(this);
}


void MainWindow::on_button_load_clicked()
{
    QString filename = "C:/Users/Lera/Documents/lab_14/build/Desktop-Debug/data.txt";

    if (!QFile::exists(filename)) {
        QMessageBox::warning(this, "Ошибка",
                             "Файл data.txt не найден в папке с программой!");
        return;
    }

    load_from_file(filename);

}

void MainWindow::remove_person(std::shared_ptr<Person> person)
{
    int index = persons.indexOf(person);

    if (index >= 0) {
        persons.remove(index);
        update_table();
    }
}

