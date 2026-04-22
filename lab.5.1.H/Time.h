#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include "Exceptions.h"

using namespace std;

class Time
{
protected: // Зробила protected, щоб клас-нащадок Bill мав доступ до цих полів
    unsigned int hour;
    unsigned int minute;
    unsigned int second;

public:
    Time();
    Time(unsigned int h, unsigned int m, unsigned int s) throw(std::out_of_range);
    // Завдання H: ініціалізація літерним рядком зі специфікацією винятку
    Time(string timeStr) throw(TimeFormatError);
    Time(unsigned int totalSeconds);
    Time(const Time& other);

    unsigned int GetHour() const { return hour; }
    unsigned int GetMinute() const { return minute; }
    unsigned int GetSecond() const { return second; }

    // Методи зі специфікацією стандартного винятку
    void SetHour(unsigned int value) throw(std::out_of_range);
    void SetMinute(unsigned int value) throw(std::out_of_range);
    void SetSecond(unsigned int value) throw(std::out_of_range);

    Time& operator=(const Time& other);
    operator string() const;

    Time& operator++();
    Time operator++(int);
    Time& operator--();
    Time operator--(int);

    int Compare(const Time& t) const;
    unsigned int ToSeconds() const;
    unsigned int ToMinutes() const;

    friend ostream& operator<<(ostream& out, const Time& t);
    friend istream& operator>>(istream& in, Time& t);
};