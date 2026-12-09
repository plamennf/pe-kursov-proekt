#include "cashier.h"
#include "inventory_manager.h"

#include <iostream>
#include <stdexcept>

Cashier::Cashier() : User() {
    
}

Cashier::Cashier(const std::string &username, const std::string &password)
    : User(username, password) {
    
}

const char *Cashier::get_role_name() const {
    return "Cashier";
}

bool Cashier::has_permission(Permission permission) const {
    return ((permission == Permission::ViewProducts) ||
            (permission == Permission::RegisterSale));
}

void Cashier::show_menu(InventoryManager &manager) {
    while (true) {
        std::cout << "\n--- Cashier menu ---\n";
        std::cout << "1. List products\n";
        std::cout << "2. Register sale\n";
        std::cout << "0. Log out\n";
        std::cout << "Choice: ";
        
        int choice = -1;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                return;
            }

            std::cin.clear();
            std::cout << "Invalid input\n";
            // The bad text is still in the buffer.
            // Discard the rest of the line, otherwise
            // get() would consume a leftover character and return without waiting.
            std::cin.ignore(10000, '\n');
            std::cout << "\nPress Enter to continue...";
            std::cin.get(); // blocks until the user presses Enter
            continue;
        }

        try {
            if (choice == 0) {
                return;
            } else if (choice == 1) {
                manager.print_products(std::cout);
            } else if (choice == 2) {
                int product_id = 0;
                double quantity = 0;
                std::cout << "Product id: ";
                std::cin >> product_id;
                std::cout << "Quantity: ";
                std::cin >> quantity;
                if (!std::cin) {
                    std::cin.clear();
                    throw std::runtime_error("Invalid input");
                }
                manager.register_sale(product_id, quantity);
                std::cout << "Sale registered\n";
            } else {
                std::cout << "Invalid choice\n";
            }
        } catch (const std::exception &e) {
            std::cout << e.what() << "\n";
        }

        // Reached after every action (success, error or invalid choice), so the user can
        // read the result before the menu is printed again.
        // ignore() first discards what is
        // left of the input line (the '\n' after the last number, or the garbage after a
        // failed read); otherwise get() would return instantly.
        std::cin.ignore(10000, '\n');
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
    }
}
