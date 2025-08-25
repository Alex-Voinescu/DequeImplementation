#include "Deque.h"
#include <iostream>


int main()
{
	Deque<double> dq;
	int index, choice;
    double value;
    do {
        std::cout << "\nMENIU DEQUE\n";
        std::cout << "1. push_back\n";
        std::cout << "2. push_front\n";
        std::cout << "3. pop_back\n";
        std::cout << "4. pop_front\n";
        std::cout << "5. front\n";
        std::cout << "6. back\n";
        std::cout << "7. at(index)\n";
        std::cout << "8. insert(index, value)\n";
        std::cout << "9. remove(index)\n";
        std::cout << "10. size\n";
        std::cout << "11. empty\n";
        std::cout << "12. clear\n";
        std::cout << "13. print\n";
        std::cout << "0. EXIT\n";
        std::cout << "Alege o optiune: ";
        std::cin >> choice;

        switch (choice) {
        case 1:
            std::cout << "Valoare: ";
            std::cin >> value;
            dq.push_back(value);
            break;
        case 2:
            std::cout << "Valoare: ";
            std::cin >> value;
            dq.push_front(value);
            break;
        case 3:
            dq.pop_back();
            break;
        case 4:
            dq.pop_front();
            break;
        case 5:
            try {
                std::cout << "Front: " << dq.front() << "\n";
            }
            catch (std::exception& e) {
                std::cout << e.what() << "\n";
            }
            break;
        case 6:
            try {
                std::cout << "Back: " << dq.back() << "\n";
            }
            catch (std::exception& e) {
                std::cout << e.what() << "\n";
            }
            break;
        case 7:
            std::cout << "Index: ";
            std::cin >> index;
            try {
                std::cout << "Element: " << dq.at(index) << "\n";
            }
            catch (std::exception& e) {
                std::cout << e.what() << "\n";
            }
            break;
        case 8:
            std::cout << "Index: ";
            std::cin >> index;
            std::cout << "Valoare: ";
            std::cin >> value;
            try {
                dq.insert(index, value);
            }
            catch (std::exception& e) {
                std::cout << e.what() << "\n";
            }
            break;
        case 9:
            std::cout << "Index: ";
            std::cin >> index;
            try {
                dq.remove(index);
            }
            catch (std::exception& e) {
                std::cout << e.what() << "\n";
            }
            break;
        case 10:
            std::cout << "Size: " << dq.getSize() << "\n";
            break;
        case 11:
            std::cout << (dq.empty() ? "Deque este gol\n" : "Deque NU este gol\n");
            break;
        case 12:
            dq.clear();
            std::cout << "Deque resetat.\n";
            break;
        case 13:
            dq.print();
            break;
        case 0:
            std::cout << "Iesire...\n";
            break;
        default:
            std::cout << "Optiune invalida!\n";
        }
    } while (choice != 0);

    return 0;
}



