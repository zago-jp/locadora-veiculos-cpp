#include "date.hpp"

bool operator<=(const Date& a, const Date& b) { // se for menor ou igual retorna verdadeiro
    if (a.year != b.year) return a.year < b.year;
    if (a.month != b.month) return a.month < b.month;
    return a.day <= b.day;
}

bool operator>=(const Date& a, const Date& b) { //operador retorna se é verdadeiro ou n
    return b <= a;
}

bool operator<(const Date& a, const Date& b) { // operador para retornar se é menor ou não 
    if (a.year != b.year) return a.year < b.year;
    if (a.month != b.month) return a.month < b.month;
    return a.day < b.day;
}

namespace {

bool isLeapYear(int year) {
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

int daysInMonth(int month, int year) {
    const int lengths[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return lengths[month - 1] + (month == 2 && isLeapYear(year));
}

int dayNumber(const Date& date) {
    const int previousYear = date.year - 1;
    int days = 365 * previousYear + previousYear / 4
        - previousYear / 100 + previousYear / 400 + date.day;
    for (int month = 1; month < date.month; ++month) {
        days += daysInMonth(month, date.year);
    }
    return days;
}

}

int days_between(const Date& start, const Date& end) {
    const int days = dayNumber(end) - dayNumber(start);
    return days == 0 ? 1 : days;
}

bool isValidDate(const Date& d, int currentYear) {
    if (d.year < 1900 || d.year > currentYear) return false;
    if (d.month < 1 || d.month > 12) return false;
    return d.day >= 1 && d.day <= daysInMonth(d.month, d.year);
}
