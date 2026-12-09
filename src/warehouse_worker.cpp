#include "warehouse_worker.h"
#include "inventory_manager.h"
#include "product.h"

#include <iostream>
#include <stdexcept>

WarehouseWorker::WarehouseWorker() : User() {
    
}

WarehouseWorker::WarehouseWorker(const std::string &username, const std::string &password)
    : User(username, password) {
    
}

const char *WarehouseWorker::get_role_name() const {
    return "Warehouse Worker";
}

bool WarehouseWorker::has_permission(Permission permission) const {
    return ((permission == Permission::ManageProducts) ||
            (permission == Permission::ViewProducts) ||
            (permission == Permission::ManageSuppliers));
}

void WarehouseWorker::show_menu(InventoryManager &manager) {
    while (true) {
        std::cout << "\n--- Warehouse worker menu ---\n";
        std::cout << "1. Add product\n";
        std::cout << "2. Edit product\n";
        std::cout << "3. Remove product\n";
        std::cout << "4. List products\n";
        std::cout << "5. Add supplier\n";
        std::cout << "6. Remove supplier\n";
        std::cout << "7. Link supplier to product\n";
        std::cout << "8. List suppliers\n";
        std::cout << "0. Log out\n";
        std::cout << "Choice: ";

        int choice = -1;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                return;
            }

            std::cin.clear();
            std::cout << "Invalid input\n";
            // The bad text is still in the buffer. Discard the rest of the line, otherwise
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
                std::string name;
                double cost_price = 0, base_sell_price = 0, quantity = 0;
                int supplier_id = -1;
                std::cout << "Name: ";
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
                int id = 0, supplier_id = -1;
                std::string name;
                double cost_price = 0, base_sell_price = 0, quantity = 0;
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
                int id = 0;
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
                int id = 0;
                std::cout << "Id of supplier to remove: ";
                std::cin >> id;
                if (!std::cin) {
                    std::cin.clear();
                    throw std::runtime_error("Invalid input");
                }
                manager.remove_and_unlink_supplier(id);
                std::cout << "Supplier removed\n";
            } else if (choice == 7) {
                int product_id = 0, supplier_id = 0;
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
            } else {
                std::cout << "Invalid choice\n";
            }
        } catch (const std::exception &e) {
            std::cout << e.what() << "\n";
        }

        // Reached after every action (success, error or invalid choice), so the user can
        // read the result before the menu is printed again. ignore() first discards what is
        // left of the input line (the '\n' after the last number, or the garbage after a
        // failed read); otherwise get() would return instantly.
        std::cin.ignore(10000, '\n');
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
    }
}
