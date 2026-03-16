#include "Fraction.h"
#include <sstream>
#include <iomanip>

Fraction::Fraction() : intPart("0"), fracPart(0) {}

Fraction::Fraction(const string& iPart, unsigned short fPart) {
    SetIntPart(iPart);
    SetFracPart(fPart);
}

Fraction::Fraction(const Fraction& other) : intPart(other.intPart), fracPart(other.fracPart) {}

void Fraction::SetIntPart(const string& val) { intPart.SetValue(val); }

void Fraction::SetFracPart(unsigned short val) { fracPart = val % FRAC_BASE; }

Fraction::operator string() const {
    stringstream ss;
    // Додаємо нулі спереду для дробової частини (наприклад, 5 стає 0005)
    ss << string(intPart) << "." << setfill('0') << setw(4) << fracPart;
    return ss.str();
}

Fraction& Fraction::operator=(const Fraction& other) {
    if (this != &other) {
        intPart = other.intPart;
        fracPart = other.fracPart;
    }
    return *this;
}

Fraction& Fraction::operator++() {
    ++intPart;
    return *this;
}

Fraction Fraction::operator++(int) {
    Fraction temp = *this;
    if (fracPart + 1 >= FRAC_BASE) {
        ++intPart;
        fracPart = 0;
    }
    else {
        fracPart++;
    }
    return temp;
}

Fraction& Fraction::operator--() {
    --intPart;
    return *this;
}

Fraction Fraction::operator--(int) {
    Fraction temp = *this;
    if (fracPart == 0) {
        if (intPart > DigitString("0")) {
            --intPart;
            fracPart = FRAC_BASE - 1;
        }
    }
    else {
        fracPart--;
    }
    return temp;
}

Fraction operator+(const Fraction& a, const Fraction& b) {
    unsigned int sumFrac = a.fracPart + b.fracPart;
    DigitString sumInt = a.intPart + b.intPart;
    if (sumFrac >= FRAC_BASE) {
        sumFrac -= FRAC_BASE;
        sumInt = sumInt + DigitString("1");
    }
    return Fraction(sumInt.GetValue(), sumFrac);
}

Fraction operator-(const Fraction& a, const Fraction& b) {
    DigitString diffInt;
    unsigned short diffFrac;

    if (a.fracPart < b.fracPart) {
        diffFrac = a.fracPart + FRAC_BASE - b.fracPart;
        diffInt = a.intPart - b.intPart - DigitString("1");
    }
    else {
        diffFrac = a.fracPart - b.fracPart;
        diffInt = a.intPart - b.intPart;
    }
    return Fraction(diffInt.GetValue(), diffFrac);
}

Fraction operator*(const Fraction& a, const Fraction& b) {
    // Зводимо все до цілих чисел: (A*10000 + a) * (B*10000 + b)
    DigitString numA = a.intPart * DigitString(to_string(FRAC_BASE)) + DigitString(to_string(a.fracPart));
    DigitString numB = b.intPart * DigitString(to_string(FRAC_BASE)) + DigitString(to_string(b.fracPart));

    DigitString product = numA * numB;

    // Ділимо на FRAC_BASE (відкидаємо зайві знаки для спрощення)
    DigitString newIntPart = product / DigitString(to_string(FRAC_BASE * FRAC_BASE));
    DigitString newFracStr = (product / DigitString(to_string(FRAC_BASE))) % DigitString(to_string(FRAC_BASE));

    return Fraction(newIntPart.GetValue(), stoi(newFracStr.GetValue()));
}

bool operator==(const Fraction& a, const Fraction& b) { return a.intPart == b.intPart && a.fracPart == b.fracPart; }
bool operator!=(const Fraction& a, const Fraction& b) { return !(a == b); }

bool operator>(const Fraction& a, const Fraction& b) {
    if (a.intPart > b.intPart) return true;
    if (a.intPart < b.intPart) return false;
    return a.fracPart > b.fracPart;
}

bool operator<(const Fraction& a, const Fraction& b) { return b > a; }
bool operator>=(const Fraction& a, const Fraction& b) { return !(a < b); }
bool operator<=(const Fraction& a, const Fraction& b) { return !(a > b); }

ostream& operator<<(ostream& out, const Fraction& obj) {
    out << string(obj);
    return out;
}

istream& operator>>(istream& in, Fraction& obj) {
    string iStr;
    unsigned short fVal;
    cout << " Integer part: "; in >> iStr;
    cout << " Fractional part (0-9999): "; in >> fVal;
    obj.SetIntPart(iStr);
    obj.SetFracPart(fVal);
    return in;
}