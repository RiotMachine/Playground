#include "Branch.h"
#include "Exception.h"
#include <iostream>
#include <vector>

int main()
{
    Branch myBank;

    myBank.loadBank("branch.txt");
    myBank.printAllStatements();

    while (true)
    {
        std::cout << "\nEnter 1 for deposit, 2 for withdraw, 3 for transfer, or 0 to exit: ";
        int x{ };
        std::cin >> x;

        if (x < 0 || x > 3)
        {
            std::cout << "Invalid option.\n";
            continue;
        }

        if (x == 0)
            break;

        std::cout << "Enter your account number: ";
        int y{ };
        std::cin >> y;
        std::cout << "Enter the amount: ";
        double z{ };
        std::cin >> z;

        try {
        switch (x)
        {
        case 1:
            myBank.deposit(z, y);
            break;
        case 2:
            myBank.withdraw(z, y);
            break;
        case 3:
            std::cout << "Enter the recipient account number: ";
            int w{ };
            std::cin >> w;
            myBank.transfer(z, y, w);
            break;
        }} catch (const std::runtime_error& ex) {
            std::cout << ex.what() <<'\n';
        }
    }

    myBank.applyMonthlyUpdates();
    std::cout << "\nFINAL VALUES" << '\n';
    myBank.printAllStatements();
    myBank.saveBank("branch.txt");
    std::cout << "\n\n";

    return 0;
}