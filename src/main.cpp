#include "inventory_manager.h"

#include <iostream>
#include <stdexcept>

int main() {
    InventoryManager manager("data");
    
    try {
        manager.load_all();
    } catch (const std::exception &e) {
        std::cout << "Failed to load data: " << e.what() << "\n";
        return 1;
    }

    std::string username, password;
    int num_tries = 0; // consecutive failed logins, reset after a successful login
    while (true) {
        try {
            std::cout << "\n--- User menu ---\n";
            std::cout << "1. Login\n";
            std::cout << "0. Exit\n";
            std::cout << "Choice: ";

            int choice;
            // operator >> leaves the stream in a fail state if the input can't be
            // parsed. !std::cin is true in that case
            if (!(std::cin >> choice)) {
                // EOF means input is closed (Ctrl+C) so no further input will arrive
                // if the program continue it'll get stuck in an infinite loop
                if (std::cin.eof()) {
                    break;
                }
                std::cin.clear(); // reset the fail flags
                std::cout << "Invalid input\n";
                std::cin.ignore(10000, '\n'); // discards the bad input
                std::cout << "\nPress Enter to continue...";
                std::cin.get(); // blocks until the user presses Enter
                continue;
            }

            if (choice == 0) {
                break;
            }

            if (choice != 1) {
                std::cout << "Invalid choice\n";
                std::cin.ignore(10000, '\n'); // discards the bad input
                std::cout << "\nPress Enter to continue...";
                std::cin.get(); // blocks until the user presses Enter
                continue;
            }
            
            std::cout << "Enter username: ";
            std::cin >> username;
            std::cout << "Enter password: ";
            std::cin >> password;
            if (!std::cin) {
                std::cin.clear();
                throw std::runtime_error("Invalid input");
            }
            
            User *user = manager.login(username, password);
            if (!user) {
                num_tries++;
                if (num_tries >= 3) {
                    std::cout << "Too many retries. Exiting" << std::endl;
                    manager.save_all();
                    return 1;
                }
                std::cout << "Invalid login. Try again" << std::endl;
                std::cin.ignore(10000, '\n'); // discards the bad input
                std::cout << "\nPress Enter to continue...";
                std::cin.get(); // blocks until the user presses Enter
                continue;
            }
            
            num_tries = 0;
            user->show_menu(manager);
            manager.logout();
        } catch (const std::exception &e) {
            std::cout << e.what() << "\n";
            std::cin.ignore(10000, '\n'); // discards the bad input
            std::cout << "\nPress Enter to continue...";
            std::cin.get(); // blocks until the user presses Enter
        }
    }

    manager.save_all();
    
    return 0;
}
