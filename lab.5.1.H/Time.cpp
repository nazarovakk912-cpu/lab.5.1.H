#include "Time.h"
#include <sstream>

Time::Time() : hour(0), minute(0), second(0) {}

Time::Time(unsigned int h, unsigned int m, unsigned int s) throw(std::out_of_range) {
    SetHour(h); SetMinute(m); SetSecond(s);
}

// Генеруємо виняток-нащадок при неправильному форматі рядка
Time::Time(string timeStr) throw(TimeFormatError) {
    unsigned int h = 0, m = 0, s = 0;
    char c1, c2;
    stringstream ss(timeStr);
    ss >> h >> c1 >> m >> c2 >> s;

    if (c1 != ':' || c2 != ':') {
        throw TimeFormatError("Помилка формату рядка! Очікується HH:MM:SS");
    }
    SetHour(h); SetMinute(m); SetSecond(s);
}

Time::Time(unsigned int totalSeconds) {
    totalSeconds %= 86400;
    SetHour(totalSeconds / 3600);
    SetMinute((totalSeconds % 3600) / 60);
    SetSecond(totalSeconds % 60);
}

Time::Time(const Time& other) {
    *this = other;
}

// Генеруємо стандартні винятки std::out_of_range
void Time::SetHour(unsigned int value) throw(std::out_of_range) {
    if (value >= 24) throw std::out_of_range("Години мають бути в межах 0-23!");
    hour = value;
}

void Time::SetMinute(unsigned int value) throw(std::out_of_range) {
    if (value >= 60) throw std::out_of_range("Хвилини мають бути в межах 0-59!");
    minute = value;
}

void Time::SetSecond(unsigned int value) throw(std::out_of_range) {
    if (value >= 60) throw std::out_of_range("Секунди мають бути в межах 0-59!");
    second = value;
}

Time& Time::operator=(const Time& other) {
    hour = other.hour;
    minute = other.minute;
    second = other.second;
    return *this;
}

Time::operator string() const {
    stringstream sout;
    if (hour < 10) sout << "0"; sout << hour << ":";
    if (minute < 10) sout << "0"; sout << minute << ":";
    if (second < 10) sout << "0"; sout << second;
    return sout.str();
}

Time& Time::operator++() {
    minute++;
    if (minute >= 60) minute = 0;
    return *this;
}

Time Time::operator++(int) {
    Time tmp = *this;
    second++;
    if (second >= 60) second = 0;
    return tmp;
}

Time& Time::operator--() {
    if (minute > 0) minute--;
    return *this;
}

Time Time::operator--(int) {
    Time tmp = *this;
    if (second > 0) second--;
    return tmp;
}

unsigned int Time::ToSeconds() const {
    return hour * 3600 + minute * 60 + second;
}

unsigned int Time::ToMinutes() const {
    unsigned int total = ToSeconds();
    return total / 60 + ((total % 60 >= 30) ? 1 : 0);
}

int Time::Compare(const Time& t) const {
    if (ToSeconds() > t.ToSeconds()) return 1;
    if (ToSeconds() < t.ToSeconds()) return -1;
    return 0;
}

ostream& operator<<(ostream& out, const Time& t) {
    out << string(t);
    return out;
}

istream& operator>>(istream& in, Time& t) {
    unsigned int h, m, s;
    cout << " Години = "; in >> h;
    cout << " Хвилини = "; in >> m;
    cout << " Секунди = "; in >> s;
    t.SetHour(h); t.SetMinute(m); t.SetSecond(s);
    return in;
}