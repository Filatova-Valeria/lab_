#ifndef PERSON_H
#define PERSON_H

#include <QString>
#include <stdexcept>

class MainWindow;

struct Birth_date {
    int day_;
    int month_;
    int year_;

    Birth_date(int day, int month, int year) {
        day_ = day;
        month_ = month;
        year_ = year;

        if (!is_date()) {
            throw std::invalid_argument("Некорректная дата");
        }
    }

    bool is_date() {
        if (month_ < 1 || month_ > 12) {
            return false;
        }
        if (year_ < 1 || year_ > 9999) {
            return false;
        }

        int days_in_month;

        switch (month_) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            days_in_month = 31;
            break;
        case 4: case 6: case 9: case 11:
            days_in_month = 30;
            break;
        case 2:
            days_in_month = 28;
            break;
        default:
            return false;
        }

        return (day_ >= 1 && day_ <= days_in_month);
    }
};

class Person : public std::enable_shared_from_this<Person> {
    protected:
        QString last_name_;
        QString first_name_;
        Birth_date birth_date_;
    public:
        Person(const QString& last_name, const QString& first_name, const Birth_date& birth_date);

        virtual ~Person() {}

        QString get_last_name() const {
            return last_name_;
        }
        QString get_first_name() const {
            return first_name_;
        }
        Birth_date get_birth_date() const {
            return birth_date_;
        }

        virtual QString get_table_name() = 0;
        virtual QString get_pass_info() = 0;
        virtual QString get_pass_date() = 0;

        virtual void Craft(MainWindow* main_win) = 0;

};

#endif // PERSON_H
