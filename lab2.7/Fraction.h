#pragma once
#include "DigitString.h"

// Дробова частина фіксована для 4 знаків (база 10000)
const unsigned short FRAC_BASE = 10000;

class Fraction {
    DigitString intPart;
    unsigned short fracPart;

public:
    Fraction();
    Fraction(const string& iPart, unsigned short fPart);
    Fraction(const Fraction& other);

    DigitString GetIntPart() const { return intPart; }
    unsigned short GetFracPart() const { return fracPart; }

    void SetIntPart(const string& val);
    void SetFracPart(unsigned short val);

    operator string() const;

    Fraction& operator=(const Fraction& other);

    Fraction& operator++();
    Fraction operator++(int);
    Fraction& operator--();
    Fraction operator--(int);

    friend Fraction operator+(const Fraction& a, const Fraction& b);
    friend Fraction operator-(const Fraction& a, const Fraction& b);
    friend Fraction operator*(const Fraction& a, const Fraction& b);

    friend bool operator==(const Fraction& a, const Fraction& b);
    friend bool operator!=(const Fraction& a, const Fraction& b);
    friend bool operator>(const Fraction& a, const Fraction& b);
    friend bool operator<(const Fraction& a, const Fraction& b);
    friend bool operator>=(const Fraction& a, const Fraction& b);
    friend bool operator<=(const Fraction& a, const Fraction& b);

    friend ostream& operator<<(ostream& out, const Fraction& obj);
    friend istream& operator>>(istream& in, Fraction& obj);
};