#ifndef AMPERSON_H
#define AMPERSON_H

#include "person.h"

class AmPerson : public Person {
    private:
        QString middle_name_;
    public:
        AmPerson(const QString& last_name, const QString& first_name, const QString& middle_name, const Birth_date& birth_date);

        virtual QString get_table_name() override;
        virtual QString get_pass_info() override;
        virtual QString get_pass_date() override;

        void Craft(MainWindow* main_win) override;
};

#endif // AMPERSON_H
