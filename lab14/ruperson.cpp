#include "ruperson.h"
#include "passform.h"
#include "mainwindow.h"

RuPerson::RuPerson(const QString& last_name, const QString& first_name, const QString& surname, const Birth_date& birth_date):
    Person(last_name, first_name, birth_date), surname_(surname) {}

QString RuPerson::get_table_name() {
    QString result = last_name_ + " " + first_name_;
    if (!surname_.isEmpty()) {
        result += " " + surname_;
    }
    return result;
}

QString RuPerson::get_pass_info() {
    QString result = last_name_ + "\n" + first_name_;
    if (!surname_.isEmpty()) {
        result += "\n" + surname_;
    }
    return result;
}

QString RuPerson::get_pass_date() {
    QString result;

    if (birth_date_.day_ < 10) {
        result += "0";
    }
    result += QString::number(birth_date_.day_) + ".";

    if (birth_date_.month_ < 10) {
        result += "0";
    }
    result += QString::number(birth_date_.month_) + ".";

    result += QString::number(birth_date_.year_);

    return result;
}

void RuPerson::Craft(MainWindow* main_win) {
    PassForm* form = new PassForm(shared_from_this(), main_win, main_win);
    form->setAttribute(Qt::WA_DeleteOnClose);
    form->show();
}
