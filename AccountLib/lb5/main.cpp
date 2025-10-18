#include <iostream>
#include "..\AccountLib\account.h"
using namespace std;

int main() {
    setlocale(LC_ALL, "ukr");

    cout << "=== Створення банкiвського рахунку ===\n";
    Account acc("Петренко", "UA123456", 7.5, 15000);

    cout << "Поточний рахунок:\n";
    acc.Display();
    cout << "Сума прописом: " << acc.sumToWords() << endl;

    int choice;
    do {
        cout << "\n========= МЕНЮ =========" << endl;
        cout << "1. Змiнити власника рахунку" << endl;
        cout << "2. Зняти грошi з рахунку" << endl;
        cout << "3. Покласти грошi на рахунок" << endl;
        cout << "4. Нарахувати вiдсотки" << endl;
        cout << "5. Перевести суму в долари" << endl;
        cout << "6. Перевести суму в євро" << endl;
        cout << "7. Вивести суму прописом" << endl;
        cout << "8. Показати поточну iнформацiю" << endl;
        cout << "0. Вихiд" << endl;
        cout << "=========================" << endl;
        cout << "Оберiть дiю: ";
        cin >> choice;

        if (choice == 1) {
            string newOwner;
            cout << "Введiть нове прiзвище: ";
            cin >> newOwner;
            acc.changeOwner(newOwner);
        }
        else if (choice == 2) {
            double sum;
            cout << "Скiльки зняти: ";
            cin >> sum;
            acc.withdraw(sum);
        }
        else if (choice == 3) {
            double sum;
            cout << "Скiльки покласти: ";
            cin >> sum;
            acc.deposit(sum);
        }
        else if (choice == 4) {
            acc.addInterest();
        }
        else if (choice == 5) {
            double rate;
            cout << "Введiть курс долара: ";
            cin >> rate;
            cout << "Баланс у доларах: " << acc.toUSD(rate) << endl;
        }
        else if (choice == 6) {
            double rate;
            cout << "Введiть курс євро: ";
            cin >> rate;
            cout << "Баланс у євро: " << acc.toEUR(rate) << endl;
        }
        else if (choice == 7) {
            cout << "Сума прописом: " << acc.sumToWords() << endl;
        }

    } while (choice != 0);

    cout << "\nРоботу завершено.\n";
    return 0;
}