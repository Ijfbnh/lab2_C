#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

// ==================== Класс Vector ====================
template <typename T>
class Vector {
private:
    T* data;
    int size;
public:
    Vector(int n) : size(n) {
        data = new T[size]();
    }
    ~Vector() { delete[] data; }

    T& operator[](int i) { return data[i]; }
    const T& operator[](int i) const { return data[i]; }

    Vector<T>& operator++() { for (int i = 0; i < size; i++) data[i]++; return *this; }
    Vector<T> operator++(int) { Vector<T> temp(*this); ++(*this); return temp; }
    Vector<T>& operator--() { for (int i = 0; i < size; i++) data[i]--; return *this; }
    Vector<T> operator--(int) { Vector<T> temp(*this); --(*this); return temp; }

    int getSize() const { return size; }
};

// ==================== Класс Matrix ====================
template <typename T>
class Matrix {
private:
    T** data;
    int rows, cols;

    void allocateMemory() {
        data = new T * [rows];
        for (int i = 0; i < rows; i++)
            data[i] = new T[cols]();
    }

    void freeMemory() {
        if (data) {
            for (int i = 0; i < rows; i++)
                delete[] data[i];
            delete[] data;
            data = nullptr;
        }
    }

public:
    Matrix(int r, int c) : rows(r), cols(c) { allocateMemory(); }

    // Конструктор копирования (глубокое копирование)
    Matrix(const Matrix<T>& other) : rows(other.rows), cols(other.cols) {
        allocateMemory();
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                data[i][j] = other.data[i][j];
    }

    // Оператор присваивания
    Matrix<T>& operator=(const Matrix<T>& other) {
        if (this == &other) return *this;
        freeMemory();
        rows = other.rows;
        cols = other.cols;
        allocateMemory();
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                data[i][j] = other.data[i][j];
        return *this;
    }

    ~Matrix() { freeMemory(); }

    T at(int i, int j) const { return data[i][j]; }
    void setAt(int i, int j, T val) { data[i][j] = val; }

    // Префиксный инкремент
    Matrix<T>& operator++() {
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                data[i][j]++;
        return *this;
    }

    // Постфиксный инкремент
    Matrix<T> operator++(int) {
        Matrix<T> temp(*this); // безопасная глубокая копия
        ++(*this);
        return temp;
    }

    // Префиксный декремент
    Matrix<T>& operator--() {
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                data[i][j]--;
        return *this;
    }

    // Постфиксный декремент
    Matrix<T> operator--(int) {
        Matrix<T> temp(*this);
        --(*this);
        return temp;
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }
};

// ==================== Класс Fraction ====================
class Fraction {
private:
    int numerator;
    int denominator;
    static int counter;

    void reduce() {
        int g = gcd(abs(numerator), abs(denominator));
        numerator /= g;
        denominator /= g;
        if (denominator < 0) { numerator = -numerator; denominator = -denominator; }
    }

public:
    Fraction(int num = 0, int den = 1) : numerator(num), denominator(den) { counter++; reduce(); }
    ~Fraction() { counter--; }

    static int getCounter() { return counter; }

    static int gcd(int a, int b) { while (b) { int t = b; b = a % b; a = t; } return a; }

    static void printAsFraction(double value) {
        int denom = 1000000;
        int num = round(value * denom);
        int g = gcd(num, denom);
        cout << (num / g) << "/" << (denom / g) << endl;
    }

    Fraction operator+(const Fraction& other) const { return Fraction(numerator * other.denominator + other.numerator * denominator, denominator * other.denominator); }
    Fraction operator-(const Fraction& other) const { return Fraction(numerator * other.denominator - other.numerator * denominator, denominator * other.denominator); }
    Fraction operator*(const Fraction& other) const { return Fraction(numerator * other.numerator, denominator * other.denominator); }
    Fraction operator/(const Fraction& other) const { return Fraction(numerator * other.denominator, denominator * other.numerator); }

    void print() const { cout << numerator << "/" << denominator << endl; }
};

int Fraction::counter = 0;

// ==================== Класс Photographer ====================
class Photographer {
private:
    string firstName, lastName, gender;
    int birthYear, startYear;
    double rating;

public:
    Photographer() : firstName(""), lastName(""), gender(""), birthYear(0), startYear(0), rating(0.0) {}
    Photographer(string fn, string ln, string g, int by, int sy)
        : firstName(fn), lastName(ln), gender(g), birthYear(by), startYear(sy), rating(0.0) {
    }

    void setFirstName(const string& fn) { firstName = fn; }
    void setLastName(const string& ln) { lastName = ln; }
    void setGender(const string& g) { gender = g; }
    void setBirthYear(int by) { birthYear = by; }
    void setStartYear(int sy) { startYear = sy; }

    void increaseRating(double val) { rating += val; }
    double getRating() const { return rating; }

    void print() const {
        cout << firstName << " " << lastName << " (" << gender << "), Born: " << birthYear
            << ", Started: " << startYear << ", Rating: " << rating << endl;
    }

    void serialize(const string& filename = "photographer.dat") const {
        ofstream out(filename, ios::binary);
        if (!out) { cout << "Cannot open file for writing\n"; return; }
        size_t len = firstName.size();
        out.write((char*)&len, sizeof(len)); out.write(firstName.c_str(), len);
        len = lastName.size(); out.write((char*)&len, sizeof(len)); out.write(lastName.c_str(), len);
        len = gender.size(); out.write((char*)&len, sizeof(len)); out.write(gender.c_str(), len);
        out.write((char*)&birthYear, sizeof(birthYear)); out.write((char*)&startYear, sizeof(startYear));
        out.write((char*)&rating, sizeof(rating));
    }

    void deserialize(const string& filename = "photographer.dat") {
        ifstream in(filename, ios::binary);
        if (!in) { cout << "Cannot open file for reading\n"; return; }
        size_t len;
        in.read((char*)&len, sizeof(len)); firstName.resize(len); in.read(&firstName[0], len);
        in.read((char*)&len, sizeof(len)); lastName.resize(len); in.read(&lastName[0], len);
        in.read((char*)&len, sizeof(len)); gender.resize(len); in.read(&gender[0], len);
        in.read((char*)&birthYear, sizeof(birthYear)); in.read((char*)&startYear, sizeof(startYear));
        in.read((char*)&rating, sizeof(rating));
    }
};

// ==================== Главная функция ====================
int main() {
    srand(static_cast<unsigned>(time(0)));

    // --- Vector ---
    Vector<int> vec(5);
    for (int i = 0; i < vec.getSize(); i++) vec[i] = i + 1;
    ++vec;
    cout << "Vector: ";
    for (int i = 0; i < vec.getSize(); i++) cout << vec[i] << " ";
    cout << "\n";

    // --- Matrix ---
    Matrix<double> mat(2, 3);
    mat.setAt(0, 0, 1.1); mat.setAt(1, 2, 3.3);
    mat++;
    cout << "Matrix:\n";
    for (int i = 0; i < mat.getRows(); i++) {
        for (int j = 0; j < mat.getCols(); j++)
            cout << mat.at(i, j) << " ";
        cout << "\n";
    }

    // --- Fraction ---
    Fraction f1(1, 2), f2(3, 4);
    Fraction f3 = f1 + f2;
    cout << "Fraction addition: "; f3.print();
    cout << "Decimal 0.43 as fraction: "; Fraction::printAsFraction(0.43);
    cout << "Active fractions: " << Fraction::getCounter() << "\n";

    // --- Photographer ---
    auto p1 = make_shared<Photographer>();
    p1->setFirstName("Ivan"); p1->setLastName("Petrov"); p1->setGender("M");
    p1->setBirthYear(1985); p1->setStartYear(2010);

    auto p2 = make_shared<Photographer>();
    p2->setFirstName("Anna"); p2->setLastName("Ivanova"); p2->setGender("F");
    p2->setBirthYear(1990); p2->setStartYear(2015);

    auto p3 = make_shared<Photographer>("Sergey", "Sidorov", "M", 1980, 2005);

    vector<shared_ptr<Photographer>> photographers = { p1, p2, p3 };

    for (int session = 0; session < 3; session++) {
        for (auto& ph : photographers) {
            int voters = rand() % 15;
            if (voters >= 10) ph->increaseRating(static_cast<double>(rand()) / RAND_MAX);
        }
    }

    sort(photographers.begin(), photographers.end(),
        [](const shared_ptr<Photographer>& a, const shared_ptr<Photographer>& b) {
            return a->getRating() > b->getRating();
        });

    cout << "\nPhotographers sorted by rating:\n";
    for (auto& ph : photographers) ph->print();

    return 0;
}
