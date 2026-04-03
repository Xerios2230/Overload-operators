#include <iostream>
#include <iomanip>
using namespace std;

class Time {
private:
    int h, m, s;

    void Normalize() {
        int total = h * 3600 + m * 60 + s;

        h = total / 3600;
        m = (total / 60) % 60;
        s = total % 60;
    }

public:
    Time() {
        h = 0;
        m = 0;
        s = 0;
    }

    Time(int hours, int minutes, int seconds) {
        h = hours;
        m = minutes;
        s = seconds;
        Normalize();
    }

    explicit Time(int seconds) {
        h = seconds / 3600;
        m = (seconds / 60) % 60;
        s = seconds % 60;
    }

    void Show() const {
        cout << setfill('0') << setw(2) << h << ":"
            << setw(2) << m << ":"
            << setw(2) << s << endl;
    }

    Time operator++(int) {
        Time temp = *this;
        s++;
        Normalize();
        return temp;
    }

    Time operator+(const Time& other) const {
        return Time(h + other.h, m + other.m, s + other.s);
    }

    Time operator-(const Time& other) const {
        int t1 = h * 3600 + m * 60 + s;
        int t2 = other.h * 3600 + other.m * 60 + other.s;

        return Time(abs(t1 - t2));
    }

    Time operator*(int value) const {
        int total = (h * 3600 + m * 60 + s) * value;
        return Time(total);
    }


    Time operator/(int value) const {
        int total = (h * 3600 + m * 60 + s) / value;
        return Time(total);
    }

    bool operator>(const Time& other) const {
        return (h * 3600 + m * 60 + s) > (other.h * 3600 + other.m * 60 + other.s);
    }

    bool operator<(const Time& other) const {
        return (h * 3600 + m * 60 + s) < (other.h * 3600 + other.m * 60 + other.s);
    }

    bool operator>=(const Time& other) const {
        return !(*this < other);
    }

    bool operator<=(const Time& other) const {
        return !(*this > other);
    }

    bool operator==(const Time& other) const {
        return (h == other.h && m == other.m && s == other.s);
    }

    bool operator!=(const Time& other) const {
        return !(*this == other);
    }
};

int main() {
    Time t1(1, 20, 30);
    Time t2(5555);

    cout << "t1: ";
    t1.Show();

    cout << "t2: ";
    t2.Show();

    t1++;
    cout << "t1 після ++: ";
    t1.Show();

    Time t3 = t1 + t2;
    cout << "t1 + t2: ";
    t3.Show();

    Time t4 = t1 - t2;
    cout << "t1 - t2: ";
    t4.Show();

    Time t5 = t1 * 2;
    cout << "t1 * 2: ";
    t5.Show();

    Time t6 = t1 / 2;
    cout << "t1 / 2: ";
    t6.Show();

    cout << "\nПорівняння:\n";
    cout << (t1 > t2) << endl;
    cout << (t1 < t2) << endl;
    cout << (t1 == t2) << endl;
    cout << (t1 != t2) << endl;

}