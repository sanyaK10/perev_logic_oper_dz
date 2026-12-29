#include <iostream>
#include <iomanip>//бібліотека C++, яка дозволяє форматувати введення та виведення даних
using namespace std;

class Time {
private:
    int hours;
    int minutes;
    int seconds;

    void normalize() {
        minutes += seconds / 60;
        seconds %= 60;
        hours += minutes / 60;
        minutes %= 60;
    }

public:
    Time() {
        hours = 0;
        minutes = 0;
        seconds = 0;
    }

    Time(int h, int m, int s) {
        hours = h;
        minutes = m;
        seconds = s;
        normalize();
    }

    friend ostream& operator<<(ostream& out, const Time& t) {
        out << setfill('0') << setw(2) << t.hours << ":"//Встановлює символ, яким заповнюються вільні місця
            << setw(2) << t.minutes << ":"//Встановлює мінімальну ширину поля виведення
            << setw(2) << t.seconds;
        return out;
    }

    friend istream& operator>>(istream& in, Time& t) {
        char separator;
        in >> t.hours >> separator >> t.minutes >> separator >> t.seconds;
        t.normalize();
        return in;
    }

    Time operator+(const Time& t) {
        Time result;
        result.hours = hours + t.hours;
        result.minutes = minutes + t.minutes;
        result.seconds = seconds + t.seconds;
        result.normalize();
        return result;
    }

    Time operator-(const Time& t) {
        Time result;
        int first = hours * 3600 + minutes * 60 + seconds;
        int second = t.hours * 3600 + t.minutes * 60 + t.seconds;
        int difference = first - second;
        if (difference < 0) {
            difference = 0;
        }
        result.hours = difference / 3600;
        result.minutes = (difference % 3600) / 60;
        result.seconds = difference % 60;
        return result;
    }
};

int main() {
    Time t1, t2;
    cout << "Enter first time (HH:MM:SS): ";
    cin >> t1;
    cout << "Enter second time (HH:MM:SS): ";
    cin >> t2;
    cout << "\nFirst time: " << t1 << "\n";
    cout << "Second time: " << t2 << "\n";
    Time t3 = t1 + t2;
    cout << "\nAddition: " << t3 << "\n";
    Time t4 = t1 - t2;
    cout << "Subtraction: " << t4 << "\n";
}