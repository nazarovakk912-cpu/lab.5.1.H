#include "Bill.h"
#include <sstream>

void Bill::UpdateAmount() {
    unsigned int mins = GetBillableMinutes();
    double total = mins * rate;
    amountToPay = total - (total * (discount / 100.0));
}

void Bill::SetSurname(string v) {
    if (!v.empty()) surname = v;
    else surname = "Невідомо";
}

void Bill::SetPhone(string v) {
    if (!v.empty()) phone = v;
    else phone = "000000";
}

// Генеруємо власні винятки і передаємо їх ЗА ВКАЗІВНИКОМ (new)
void Bill::SetRate(double v) throw(BillLogicError*) {
    if (v < 0) throw new BillLogicError("Тариф не може бути від'ємним!");
    rate = v;
    UpdateAmount();
}

void Bill::SetDiscount(double v) throw(BillLogicError*) {
    if (v < 0 || v > 100) throw new BillLogicError("Знижка має бути в межах 0-100%!");
    discount = v;
    UpdateAmount();
}

void Bill::SetEndTime(Time v) throw(BillLogicError*) {
    // Порівнюємо endTime з *this (бо Bill тепер і є часом початку)
    if (v.Compare(*this) < 0) {
        throw new BillLogicError("Час завершення передує часу початку!");
    }
    endTime = v;
    UpdateAmount();
}

// Конструктори. 
Bill::Bill() : Time(), surname(""), phone(""), rate(0), discount(0), amountToPay(0) {}

Bill::Bill(string s_name, string ph, double r, double disc, Time start, Time end)
    : Time(start) 
{
    SetSurname(s_name); SetPhone(ph); SetRate(r); SetDiscount(disc);
    SetEndTime(end);
}

Bill::Bill(const Bill& other) : Time(other) { *this = other; }

Bill& Bill::operator=(const Bill& other) {
    Time::operator=(other); // Копіюємо базову частину
    surname = other.surname;
    phone = other.phone;
    rate = other.rate;
    discount = other.discount;
    endTime = other.endTime;
    amountToPay = other.amountToPay;
    return *this;
}

Bill::operator string() const {
    stringstream sout;
    sout << "Платник: " << surname << " (Тел: " << phone << ").\n"
        << "Час: з " << Time::operator string() << " до " << string(endTime) << ".\n"
        << "Тривалість: " << GetBillableMinutes() << " хв. Тариф: " << rate << " грн/хв.\n"
        << "Знижка: " << discount << "%. До оплати: " << amountToPay << " грн.";
    return sout.str();
}

Bill& Bill::operator++() { SetRate(rate + 1.0); return *this; }
Bill Bill::operator++(int) { Bill tmp = *this; SetDiscount(discount + 1.0); return tmp; }
Bill& Bill::operator--() { if (rate >= 1.0) SetRate(rate - 1.0); return *this; }
Bill Bill::operator--(int) { Bill tmp = *this; if (discount >= 1.0) SetDiscount(discount - 1.0); return tmp; }

unsigned int Bill::GetBillableMinutes() const {
    unsigned int s1 = this->ToSeconds(); // this - це час початку
    unsigned int s2 = endTime.ToSeconds();
    if (s2 <= s1) return 0;
    unsigned int diff = s2 - s1;
    return (diff / 60) + ((diff % 60 != 0) ? 1 : 0);
}

ostream& operator<<(ostream& out, const Bill& b) {
    out << string(b);
    return out;
}

istream& operator>>(istream& in, Bill& b) {
    string n, p; double r, d; Time t1, t2;
    cout << " Прізвище: "; in >> n;
    cout << " Телефон: "; in >> p;
    cout << " Тариф (грн/хв): "; in >> r;
    cout << " Знижка (%): "; in >> d;
    cout << "--- Час початку ---" << endl; in >> t1;
    cout << "--- Час завершення ---" << endl; in >> t2;

    b.SetSurname(n); b.SetPhone(p);
    b.SetHour(t1.GetHour()); b.SetMinute(t1.GetMinute()); b.SetSecond(t1.GetSecond());

    b.SetRate(r); b.SetDiscount(d);
    b.SetEndTime(t2);
    return in;
}