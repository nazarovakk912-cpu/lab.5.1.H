#include <iostream>
#include <Windows.h>
#include "Bill.h"
#include "Time.h"

using namespace std;

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

// 1. Стандартний виняток (Передача за ЗНАЧЕННЯМ)
    cout << "[ТЕСТ 1: Стандартний виняток (за значенням)]" << endl;
    try {
        Time t1;
        cout << "Спроба встановити години = 25..." << endl;
        t1.SetHour(25);// Генерує std::out_of_range
    }
    catch (std::out_of_range e ) { // Ловимо за значенням
        cout << "ОБРОБЛЕНО: " << e.what() << endl;
    }


    // 2. Виняток-нащадок (Передача за ПОСИЛАННЯМ)
    cout << "\n[ТЕСТ 2: Виняток-нащадок (за посиланням)]" << endl;
    try {
        cout << "Спроба ініціалізувати час неправильним рядком '12-30-00'..." << endl;
        Time t2("12-30-00"); // Генерує TimeFormatError
    }
    catch (const TimeFormatError& e) { // Ловимо за посиланням
        cout << "ОБРОБЛЕНО: " << e.what() << endl;
    }


    // 3. Власний виняток (Передача за ВКАЗІВНИКОМ)
    cout << "\n[ТЕСТ 3: Власний виняток (за вказівником)]" << endl;
    try {
        cout << "Створення платежу з неправильним часом (кінець передує початку)..." << endl;
        Time start(12, 0, 0);
        Time end(11, 0, 0); // Нелогічно: кінець раніше початку

        Bill myBill("Шевченко", "0991234567", 5.0, 0.0, start, end); // Генерує BillLogicError*
    }
    catch (BillLogicError* e) { // Ловимо за вказівником
        cout << "ОБРОБЛЕНО: " << e->GetMessage() << endl;
        delete e; // ОБОВ'ЯЗКОВО звільняємо пам'ять!
    }

    cout << "\n=============================================\n";
    cout << "Всі винятки успішно відпрацювали. Програма завершена без крашу.\n";

    return 0;
}