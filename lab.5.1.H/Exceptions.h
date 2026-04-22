#pragma once
#include <stdexcept>
#include <string>

// 1. Виняток-нащадок від стандартного (будемо передавати за ПОСИЛАННЯМ)
class TimeFormatError : public std::invalid_argument {
public:
    TimeFormatError(const std::string& msg) : std::invalid_argument(msg) {}
};

// 2. Власний виняток, не пов'язаний зі стандартною бібліотекою (будемо передавати за ВКАЗІВНИКОМ)
class BillLogicError {
    std::string message;
public:
    BillLogicError(const std::string& msg) : message(msg) {}
    std::string GetMessage() const { return message; }
};