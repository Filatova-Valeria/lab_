#include "amperson.h"
#include "passform.h"
#include "mainwindow.h"

AmPerson::AmPerson(const QString& last_name, const QString& first_name, const QString& middle_name, const Birth_date& birth_date):
    Person(last_name, first_name, birth_date), middle_name_(middle_name) {}

QString AmPerson::get_table_name() {
    return first_name_ + " " + middle_name_ + " " + last_name_;
}

QString AmPerson::get_pass_info() {
    return first_name_ + "\n" + middle_name_ + "\n" + last_name_;
}

QString AmPerson::get_pass_date() {
    QString result;

    if (birth_date_.month_ < 10) {
        result += "0";
    }
    result += QString::number(birth_date_.month_) + "-";

    if (birth_date_.day_ < 10) {
        result += "0";
    }
    result += QString::number(birth_date_.day_) + "-";

    result += QString::number(birth_date_.year_);

    return result;
}

void AmPerson::Craft(MainWindow* main_win) {
    PassForm* form = new PassForm(shared_from_this(), main_win, main_win);
    form->setAttribute(Qt::WA_DeleteOnClose);
    form->show();
}
