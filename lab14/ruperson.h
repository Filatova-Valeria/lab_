#ifndef RUPERSON_H
#define RUPERSON_H

#include "person.h"

class RuPerson : public Person {
    private:
        QString surname_;
    public:
        RuPerson(const QString& last_name, const QString& first_name, const QString& surname, const Birth_date& birth_date);

        virtual QString get_table_name() override;
        virtual QString get_pass_info() override;
        virtual QString get_pass_date() override;

        void Craft(MainWindow* main_win) override;
};

#endif // RUPERSON_H
