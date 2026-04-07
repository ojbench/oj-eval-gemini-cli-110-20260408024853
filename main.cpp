#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <cmath>

using namespace std;

const int month_days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

class Date
{
private:
    int _year;
    int _month;
    int _day;

    bool isLeapYear(int year) const {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    int getMonthDays(int year, int month) const {
        if (month == 2 && isLeapYear(year)) {
            return 29;
        }
        return month_days[month];
    }

    bool isValid(int year, int month, int day) const {
        if (year < 1 || month < 1 || month > 12 || day < 1) return false;
        if (day > getMonthDays(year, month)) return false;
        return true;
    }

    int toDays() const {
        int y = _year - 1;
        int leapYears = y / 4 - y / 100 + y / 400;
        int days = leapYears * 366 + (y - leapYears) * 365;
        for (int m = 1; m < _month; ++m) {
            days += getMonthDays(_year, m);
        }
        days += _day;
        return days;
    }

    void fromDays(int days) {
        int y = days / 366;
        if (y == 0) y = 1;
        
        int y_minus_1 = y - 1;
        int leapYears = y_minus_1 / 4 - y_minus_1 / 100 + y_minus_1 / 400;
        int days_up_to_y = leapYears * 366 + (y_minus_1 - leapYears) * 365;
        
        while (days_up_to_y >= days) {
            y--;
            y_minus_1 = y - 1;
            leapYears = y_minus_1 / 4 - y_minus_1 / 100 + y_minus_1 / 400;
            days_up_to_y = leapYears * 366 + (y_minus_1 - leapYears) * 365;
        }
        
        _year = y;
        int rem = days - days_up_to_y;
        
        while (true) {
            int yDays = isLeapYear(_year) ? 366 : 365;
            if (rem > yDays) {
                rem -= yDays;
                _year++;
            } else {
                break;
            }
        }
        
        _month = 1;
        while (true) {
            int mDays = getMonthDays(_year, _month);
            if (rem > mDays) {
                rem -= mDays;
                _month++;
            } else {
                break;
            }
        }
        _day = rem;
    }

public:
    Date() : _year(1900), _month(1), _day(1) {}

    Date(int yy, int mm, int dd) {
        if (isValid(yy, mm, dd)) {
            _year = yy;
            _month = mm;
            _day = dd;
        } else {
            _year = 1900;
            _month = 1;
            _day = 1;
        }
    }

    Date& operator++() {
        *this = *this + 1;
        return *this;
    }

    Date operator++(int) {
        Date temp = *this;
        *this = *this + 1;
        return temp;
    }

    Date& operator--() {
        *this = *this - 1;
        return *this;
    }

    Date operator--(int) {
        Date temp = *this;
        *this = *this - 1;
        return temp;
    }

    Date operator+(int days) const {
        Date res;
        res.fromDays(this->toDays() + days);
        return res;
    }

    Date operator-(int days) const {
        Date res;
        res.fromDays(this->toDays() - days);
        return res;
    }

    bool operator<(const Date& other) const {
        if (_year != other._year) return _year < other._year;
        if (_month != other._month) return _month < other._month;
        return _day < other._day;
    }

    int operator-(const Date& other) const {
        return std::abs(this->toDays() - other.toDays());
    }

    friend std::ostream& operator<<(std::ostream& os, const Date& d) {
        os << d._year << "-" << d._month << "-" << d._day;
        return os;
    }
};

void Test()
{
    int op;
    cin >> op;
    int yy, mm, dd;
    if (op == 1 || op == 0)
    {
        Date d0;
        Date d1(2000, 2, 29);
        Date d2(1900, 2, 29);
        cout << d0 << endl;
        cout << d1 << endl;
        cout << d2 << endl;
        //d0.out(); d1.out(); d2.out();
    }
    if (op == 2 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        for (int i=0;i<5;++i) cout << ++d0 << endl; //(++d0).out();
        for (int i=0;i<5;++i) cout << d0++ << endl; //(d0++).out();
        for (int i=0;i<5;++i) cout << d0-- << endl; //(d0--).out();
        for (int i=0;i<2;++i) cout << --d0 << endl; //(--d0).out();
        cout << d0 << endl;
        //d0.out();
    }
    if (op == 3 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        cout << d0 + 100 << endl;
        // (d0+100).out();
        cout << d0 - 1000 << endl;
        // (d0-1000).out();
    }
    if (op == 4 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        Date d1(2020, 12, 21);
        cout << (d0 < d1) << endl;
    }
    if (op == 5 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        Date d1(1912, 6, 23);
        cout << d0 - d1 << endl;
    }
}

int main()
{
    Test();
    return 0;
}
