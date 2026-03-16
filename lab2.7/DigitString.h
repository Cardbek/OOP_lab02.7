#pragma once
#include <iostream>
#include <string>

using namespace std;

class DigitString {
    string value;

    // Допоміжний метод для видалення зайвих нулів спереду
    void RemoveLeadingZeros();

public:
    DigitString();
    DigitString(const string& val);
    DigitString(const DigitString& other);

    string GetValue() const { return value; }
    void SetValue(const string& val);

    operator string() const;

    // Обов'язково методи класу
    DigitString& operator=(const DigitString& other);
    DigitString& operator++();    // префіксний
    DigitString operator++(int);  // постфіксний
    DigitString& operator--();    // префіксний
    DigitString operator--(int);  // постфіксний

    // Бінарні арифметичні операції (дружні функції)
    friend DigitString operator+(const DigitString& a, const DigitString& b);
    friend DigitString operator-(const DigitString& a, const DigitString& b);
    friend DigitString operator*(const DigitString& a, const DigitString& b);
    friend DigitString operator/(const DigitString& a, const DigitString& b);
    friend DigitString operator%(const DigitString& a, const DigitString& b);

    // Операції порівняння (дружні функції)
    friend bool operator==(const DigitString& a, const DigitString& b);
    friend bool operator!=(const DigitString& a, const DigitString& b);
    friend bool operator>(const DigitString& a, const DigitString& b);
    friend bool operator<(const DigitString& a, const DigitString& b);
    friend bool operator>=(const DigitString& a, const DigitString& b);
    friend bool operator<=(const DigitString& a, const DigitString& b);

    friend ostream& operator<<(ostream& out, const DigitString& obj);
    friend istream& operator>>(istream& in, DigitString& obj);
};