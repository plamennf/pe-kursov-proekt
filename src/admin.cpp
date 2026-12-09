#include "admin.h"
#include "inventory_manager.h"
#include "cashier.h"
#include "warehouse_worker.h"

#include <iostream>
#include <stdexcept>

Admin::Admin() : User() {
    
}

Admin::Admin(const std::string &username, const std::string &password)
    : User(username, password) {
    
}

const char *Admin::get_role_name() const {
    return "Admin";
}

bool Admin::has_permission(Permission permission) const {
    return true;
}

void Admin::show_menu(InventoryManager &manager) {
    while (true) {
        std::cout << "\n--- Admin menu ---\n";
        std::cout << "1. Add product\n";
        std::cout << "2. Edit product\n";
        std::cout << "3. Remove product\n";
        std::cout << "4. List products\n";
        std::cout << "5. Add supplier\n";
        std::cout << "6. Remove supplier\n";
        std::cout << "7. Link supplier to product\n";
        std::cout << "8. List suppliers\n";
        std::cout << "9. Set global discount\n";
        std::cout << "10. Register sale\n";
        std::cout << "11. List sales\n";
        std::cout << "12. View report\n";
        std::cout << "13. Add user\n";
        std::cout << "0. Log out\n";
        std::cout << "Choice: ";

        int choice = -1;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                return;
            }

            std::cin.clear();
            std::cout << "Invalid input\n";
            std::cin.ignore(10000, '\n'); // discards the bad input
            std::cout << "\nPress Enter to continue...";
            std::cin.get(); // blocks until the user presses Enter
            continue;
        }

        // Every call can throw, so this try/catch is here to catch that exception
        // and return to this menu instead of the try/catch in main.cpp
        try {
            if (choice == 0) {
                return;
            } else if (choice == 1) {
                std::string name;
                double cost_price, base_sell_price, quantity;
                int supplier_id;
                std::cout << "Name: ";
                // A plain `cin >> name` would stop at the first space. getline reads the whole
                // line so names like "Olive oil" work. std::ws first skips the newline left in
                // the buffer by the previous `cin >> choice`; without it getline would
                // immediately return an empty string
                std::getline(std::cin >> std::ws, name);
                std::cout << "Cost price: ";
                std::cin >> cost_price;
                std::cout << "Base sell price: ";
                std::cin >> base_sell_price;
                std::cout << "Quantity: ";
                std::cin >> quantity;
                std::cout << "Supplier id (-1 for none): ";
                std::cin >> supplier_id;
                if (!std::cin) {
                    std::cin.clear();
                    throw std::runtime_error("Invalid input");
                }
                manager.add_product(name, cost_price, base_sell_price, quantity, supplier_id);
                std::cout << "Product added\n";
            } else if (choice == 2) {
                int id, supplier_id;
                std::string name;
                double cost_price, base_sell_price, quantity;
                std::cout << "Id of product to edit: ";
                std::cin >> id;
                std::cout << "New name: ";
                std::getline(std::cin >> std::ws, name);
                std::cout << "New cost price: ";
                std::cin >> cost_price;
                std::cout << "New base sell price: ";
                std::cin >> base_sell_price;
                std::cout << "New quantity: ";
                std::cin >> quantity;
                std::cout << "New supplier id (-1 for none): ";
                std::cin >> supplier_id;
                if (!std::cin) {
                    std::cin.clear();
                    throw std::runtime_error("Invalid input");
                }
                Product updated(id, name, cost_price, base_sell_price, quantity, supplier_id);
                manager.edit_product(id, updated);
                std::cout << "Product updated\n";
            } else if (choice == 3) {
                int id;
                std::cout << "Id of product to remove: ";
                std::cin >> id;
                if (!std::cin) {
                    std::cin.clear();
                    throw std::runtime_error("Invalid input");
                }
                manager.remove_product(id);
                std::cout << "Product removed\n";
            } else if (choice == 4) {
                manager.print_products(std::cout);
            } else if (choice == 5) {
                std::string name, phone;
                std::cout << "Name: ";
                std::getline(std::cin >> std::ws, name);
                std::cout << "Phone: ";
                std::cin >> phone;
                if (!std::cin) {
                    std::cin.clear();
                    throw std::runtime_error("Invalid input");
                }
                manager.add_supplier(name, phone);
                std::cout << "Supplier added\n";
            } else if (choice == 6) {
                int id;
                std::cout << "Id of supplier to remove: ";
                std::cin >> id;
                if (!std::cin) {
                    std::cin.clear();
                    throw std::runtime_error("Invalid input");
                }
                manager.remove_and_unlink_supplier(id);
                std::cout << "Supplier removed\n";
            } else if (choice == 7) {
                int product_id, supplier_id;
                std::cout << "Product id: ";
                std::cin >> product_id;
                std::cout << "Supplier id: ";
                std::cin >> supplier_id;
                if (!std::cin) {
                    std::cin.clear();
                    throw std::runtime_error("Invalid input");
                }
                manager.link_supplier(product_id, supplier_id);
                std::cout << "Supplier linked to product\n";
            } else if (choice == 8) {
                manager.print_suppliers(std::cout);
            } else if (choice == 9) {
                double global_discount;
                std::cout << "New global discount (percent): ";
                std::cin >> global_discount;
                if (!std::cin) {
                    std::cin.clear();
                    throw std::runtime_error("Invalid input");
                }
                manager.set_global_discount(global_discount);
                std::cout << "Global discount set\n";
            } else if (choice == 10) {
                int product_id;
                double quantity;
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
            } else if (choice == 11) {
                manager.print_sales(std::cout);
            } else if (choice == 12) {
                std::cout << manager.generate_report() << std::endl;
            } else if (choice == 13) {
                std::string username, password;
                int role;
                std::cout << "Username: ";
                std::cin >> username;
                std::cout << "Password: ";
                std::cin >> password;
                std::cout << "Role (1 = Admin, 2 = Cashier, 3 = Warehouse Worker): ";
                std::cin >> role;
                if (!std::cin) {
                    std::cin.clear();
                    throw std::runtime_error("Invalid input");
                }

                // The manager takes ownership of the raw pointer on success and
                // deletes it itself on failure, so we must not delete it here.
                if (role == 1) {
                    manager.add_user(new Admin(username, password));
                } else if (role == 2) {
                    manager.add_user(new Cashier(username, password));
                } else if (role == 3) {
                    manager.add_user(new WarehouseWorker(username, password));
                } else {
                    throw std::runtime_error("Invalid role");
                }
                std::cout << "User added\n";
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
