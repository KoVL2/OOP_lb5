#pragma once
#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
using namespace std;

class Account {
private:
    string owner;
    string number;
    double percent;
    double balance;

public:
    //Конструктори
    Account(); // конструктор за замовчуванням
    Account(string own, string num); // конструктор із власником і номером
    Account(string own, string num, double perc, double bal); // повний конструктор

    //Методи
    void Init(string own, string num, double perc, double bal);
    void Read();
    void Display();
    string toString();

    void changeOwner(string newOwner);
    void withdraw(double amount);
    void deposit(double amount);
    void addInterest();

    double toUSD(double rate);
    double toEUR(double rate);
    string sumToWords();
};

#endif
