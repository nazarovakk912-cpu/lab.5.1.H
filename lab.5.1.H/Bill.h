#pragma once
#include <iostream>
#include <string>
#include "Time.h"
#include "Exceptions.h"

using namespace std;

class Bill : public Time
{
    string surname;
    string phone;
    double rate;
    double discount;
    Time endTime; 
    double amountToPay;

    void UpdateAmount();

public:
    Bill();
    Bill(string s_name, string ph, double r, double disc, Time start, Time end);
    Bill(const Bill& other);

    void SetSurname(string value);
    void SetPhone(string value);

    // Специфікація власних винятків (за вказівником)
    void SetRate(double value) throw(BillLogicError*);
    void SetDiscount(double value) throw(BillLogicError*);
    void SetEndTime(Time value) throw(BillLogicError*);

    unsigned int GetBillableMinutes() const;

    Bill& operator=(const Bill& other);
    operator string() const;

    Bill& operator++();
    Bill operator++(int);
    Bill& operator--();
    Bill operator--(int);

    friend ostream& operator<<(ostream& out, const Bill& b);
    friend istream& operator>>(istream& in, Bill& b);
};