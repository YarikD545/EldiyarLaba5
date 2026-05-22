#include <iostream>
using namespace std;

class Fraction {
private:
    int numerator;     
    int denominator;   

public:
    Fraction() {
        numerator = 0;
        denominator = 1;
    }

    // Конструктор с одним параметром (десятичная дробь)
    Fraction(double decimal) {
        denominator = 1;
        while (decimal != (int)decimal) {
            decimal *= 10;
            denominator *= 10;
        }
        numerator = (int)decimal;
        reduce(); 
    }

    // Конструктор с 2 параметрами (знаменатель не может быть 0)
    Fraction(int num, int denom) {
        if (denom == 0) {
            cout << "Знаменатель не может быть 0! Установлен знаменатель 1" << endl;
            numerator = num;
            denominator = 1;
        }
        else {
            numerator = num;
            denominator = denom;
        }
        if (denominator < 0) {
            numerator = -numerator;
            denominator = -denominator;
        }
        reduce();
    }

    // Геттеры
    int getNumerator() {
        return numerator;
    }

    int getDenominator() {
        return denominator;
    }

    // Сеттеры 
    void setNumerator(int num) {
        numerator = num;
        reduce();
    }

    void setDenominator(int denom) {
        if (denom != 0) {
            denominator = denom;
            if (denominator < 0) {
                numerator = -numerator;
                denominator = -denominator;
            }
            reduce();
        }
        else {
            cout << "Ошибка: знаменатель не может быть 0!" << endl;
        }
    }

    void show() {
        cout << numerator << "/" << denominator;
    }

    double getDouble() {
        return (double)numerator / denominator;
    }

    // Сокращение дроби
    void reduce() {
        int a = abs(numerator);
        int b = abs(denominator);

        // Алгоритм Евклида для нахождения НОД
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }

        int gcd = a; 

        numerator /= gcd;
        denominator /= gcd;
    }

    // Сравнение дробей
    int compare(Fraction f) {
        double val1 = (double)numerator / denominator;
        double val2 = (double)f.numerator / f.denominator;

        if (val1 < val2) return -1;  
        if (val1 > val2) return 1;   
        return 0;                     
    }

    // Сложение
    Fraction add(Fraction f) {
        int newNum = numerator * f.denominator + f.numerator * denominator;
        int newDen = denominator * f.denominator;
        return Fraction(newNum, newDen);
    }

    // Вычитание
    Fraction subtract(Fraction f) {
        int newNum = numerator * f.denominator - f.numerator * denominator;
        int newDen = denominator * f.denominator;
        return Fraction(newNum, newDen);
    }

    // Умножение
    Fraction multiply(Fraction f) {
        int newNum = numerator * f.numerator;
        int newDen = denominator * f.denominator;
        return Fraction(newNum, newDen);
    }

    // Деление
    Fraction divide(Fraction f) {
        if (f.numerator == 0) {
            cout << "Ошибка: деление на ноль!" << endl;
            return Fraction(0, 1);
        }
        int newNum = numerator * f.denominator;
        int newDen = denominator * f.numerator;
        return Fraction(newNum, newDen);
    }
};

int main() {
    setlocale(LC_ALL, "RU");
    cout << "1. Конструктор по умолчанию: ";
    Fraction f1;
    f1.show();
    cout << endl;

    cout << "2. Конструктор из десятичной дроби 0.50: ";
    Fraction f2(0.50);
    f2.show();
    cout << endl;

    cout << "   Конструктор из десятичной дроби 0.125: ";
    Fraction f3(0.125);
    f3.show();
    cout << endl;

    cout << "3. Конструктор из 2/4: ";
    Fraction f4(2, 4);
    f4.show();
    cout  << endl;

    cout << "   Конструктор из 5/-8: ";
    Fraction f5(5, -8);
    f5.show();
    cout << endl;

    cout << "\n4. Геттеры и сеттеры:" << endl;
    Fraction f6(3, 4);
    cout << "   Дробь: ";
    f6.show();
    cout << "\n   Числитель = " << f6.getNumerator();
    cout << ", Знаменатель = " << f6.getDenominator() << endl;

    f6.setNumerator(6);
    cout << "   После setNumerator(6): ";
    f6.show();
    cout << endl;

    f6.setDenominator(8);
    cout << "   После setDenominator(8): ";
    f6.show();
    cout << endl;

    // Тест 5: Преобразование в double
    cout << "\n5. Преобразование в double:" << endl;
    Fraction f7(3, 4);
    cout << "   ";
    f7.show();
    cout << " = " << f7.getDouble() << endl;

    // Тест 6: Сравнение дробей
    cout << "\n6. Сравнение дробей:" << endl;
    Fraction f8(1, 2);
    Fraction f9(2, 3);
    cout << "   ";
    f8.show();
    cout << " и ";
    f9.show();
    cout << " - ";
    int cmp = f8.compare(f9);
    if (cmp < 0) cout << "первая меньше" << endl;
    else if (cmp > 0) cout << "первая больше" << endl;
    else cout << "равны" << endl;

    cout << "\n7. Арифметические операции:" << endl;
    Fraction a(1, 3);
    Fraction b(1, 6);

    cout << "   a = ";
    a.show();
    cout << endl;
    cout << "   b = ";
    b.show();
    cout << endl;

    cout << "   a + b = ";
    a.add(b).show();
    cout << endl;

    cout << "   a - b = ";
    a.subtract(b).show();
    cout << endl;

    cout << "   a * b = ";
    a.multiply(b).show();
    cout << endl;

    cout << "   a / b = ";
    a.divide(b).show();
    cout << endl;

    return 0;
}