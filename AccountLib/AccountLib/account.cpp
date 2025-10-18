#include "account.h"
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

//КОНСТРУКТОРИ
Account::Account() {
    owner = "Невідомий";
    number = "000000";
    percent = 0.0;
    balance = 0.0;
}

Account::Account(string own, string num) {
    owner = own;
    number = num;
    percent = 5.0;
    balance = 1000.0;
}

Account::Account(string own, string num, double perc, double bal) {
    owner = own;
    number = num;
    percent = perc;
    balance = bal;
}

//МЕТОДИ
void Account::Init(string own, string num, double perc, double bal) {
    owner = own;
    number = num;
    percent = perc;
    balance = bal;
}

void Account::Read() {
    cout << "Введiть прiзвище власника: ";
    cin >> owner;
    cout << "Введiть номер рахунку: ";
    cin >> number;
    cout << "Введiть вiдсоток нарахування: ";
    cin >> percent;
    cout << "Введiть суму (грн): ";
    cin >> balance;
}

void Account::Display() {
    cout << toString() << endl;
}

string Account::toString() {
    ostringstream ss;
    ss << "Власник: " << owner
        << " | Рахунок: " << number
        << " | Вiдсоток: " << percent << "%"
        << " | Баланс: " << balance << " грн";
    return ss.str();
}

void Account::changeOwner(string newOwner) {
    owner = newOwner;
    cout << "Власника змiнено успiшно!" << endl;
}

void Account::withdraw(double amount) {
    if (amount > balance)
        cout << "Недостатньо коштiв на рахунку!" << endl;
    else {
        balance -= amount;
        cout << "Знято " << amount << " грн. Поточний баланс: " << balance << " грн" << endl;
    }
}

void Account::deposit(double amount) {
    balance += amount;
    cout << "Поповнено на " << amount << " грн. Поточний баланс: " << balance << " грн" << endl;
}

void Account::addInterest() {
    double added = balance * percent / 100.0;
    balance += added;
    cout << "Нараховано " << added << " грн вiдсоткiв. Поточний баланс: " << balance << " грн" << endl;
}

double Account::toUSD(double rate) {
    return balance / rate;
}

double Account::toEUR(double rate) {
    return balance / rate;
}

//функції для sumToWords
static const vector<string> units = { "", "один", "два", "три", "чотири", "п'ять", "шiсть", "сiм", "вiсiм", "дев'ять" };
static const vector<string> units_fem = { "", "одна", "двi", "три", "чотири", "п'ять", "шiсть", "сiм", "вiсiм", "дев'ять" };
static const vector<string> teens = { "десять", "одинадцять", "дванадцять", "тринадцять", "чотирнадцять", "п'ятнадцять", "шiстнадцять", "сiмнадцять", "вiсiмнадцять", "дев'ятнадцять" };
static const vector<string> tens = { "", "", "двадцять", "тридцять", "сорок", "п'ятдесят", "шiстдесят", "сiмдесят", "вiсiмдесят", "дев'яносто" };
static const vector<string> hundreds = { "", "сто", "двiстi", "триста", "чотириста", "п'ятсот", "шiстсот", "сiмсот", "вiсiмсот", "дев'ятьсот" };

string threeDigitToWords(int n, bool feminine) {
    string res;
    if (n == 0) return "";
    int h = n / 100, t = (n / 10) % 10, u = n % 10;

    if (h > 0) res += hundreds[h] + " ";
    if (t == 1) res += teens[u];
    else {
        if (t > 1) res += tens[t] + " ";
        if (u > 0) res += (feminine ? units_fem[u] : units[u]);
    }
    return res;
}

string hryvniaForm(int n) {
    int last2 = n % 100, last = n % 10;
    if (last2 >= 11 && last2 <= 14) return "гривень";
    if (last == 1) return "гривня";
    if (last >= 2 && last <= 4) return "гривні";
    return "гривень";
}

string thousandForm(int n) {
    int last2 = n % 100, last = n % 10;
    if (last2 >= 11 && last2 <= 14) return "тисяч";
    if (last == 1) return "тисяча";
    if (last >= 2 && last <= 4) return "тисячі";
    return "тисяч";
}

string Account::sumToWords() {
    long long n = static_cast<long long>(balance);
    if (n == 0) return "нуль гривень";

    string result;
    int thousands = static_cast<int>((n / 1000) % 1000);
    int rem = static_cast<int>(n % 1000);

    if (thousands > 0) {
        result += threeDigitToWords(thousands, true) + " " + thousandForm(thousands) + " ";
    }
    if (rem > 0) result += threeDigitToWords(rem, false);
    result += " " + hryvniaForm(static_cast<int>(n));
    return result;
}
