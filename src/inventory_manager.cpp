#include "inventory_manager.h"
#include "admin.h"
#include "cashier.h"
#include "warehouse_worker.h"

#include <exception>
#include <sstream>
#include <string.h>
#include <fstream>
#include <filesystem>
#include <stdexcept>

#include <unordered_map> // For hash

/*
  Every public operation starts with the same two guards: someone must be logged in,
  and their role must have the matching Permission. If either of these guards fails,
  an exception is thrown
*/

/*
  The checks are written as !(x >= 0) instead of x < 0, because
  !(x >= 0) fails on NaNs, but x < 0 doesn't so it could potentially let
  erroneous input through
*/

InventoryManager::InventoryManager()
    : current_user(nullptr), global_discount(0.0),
      next_product_id(0), next_supplier_id(0), next_sale_id(0) {
    
}

InventoryManager::InventoryManager(const std::string &data_directory)
    : current_user(nullptr), global_discount(0.0),
      next_product_id(0), next_supplier_id(0), next_sale_id(0),
      data_directory(data_directory) {
    
}

InventoryManager::~InventoryManager() {
    for (User *user : users) {
        delete user;
    }
}

void InventoryManager::add_product(const std::string &name, double cost_price, double base_sell_price,  double quantity, int supplier_id) {
    if (!current_user) {
        throw std::runtime_error("Trying to add product without being logged in");
    }

    if (!current_user->has_permission(Permission::ManageProducts)) {
        throw std::runtime_error("User doesn't have permission to add products");
    }

    if (name.empty()) {
        throw std::runtime_error("Product name can't be empty");
    }

    // The data files are comma separated, so a comma inside a value would shift
    // every field after it when the file is loaded again.
    if (name.find(',') != std::string::npos) {
        throw std::runtime_error("Product name can't contain a comma");
    }

    if (!(cost_price >= 0)) {
        throw std::runtime_error("Cost price can't be negative");
    }

    if (!(base_sell_price >= 0)) {
        throw std::runtime_error("Base sell price can't be negative");
    }

    if (!(quantity >= 0)) {
        throw std::runtime_error("Quantity can't be negative");
    }

    if (supplier_id != -1 && !find_supplier(supplier_id)) {
        throw std::runtime_error("Supplier doesn't exist");
    }
    
    Product product(next_product_id, name, cost_price, base_sell_price, quantity, supplier_id);
    products.push_back(product);
    next_product_id++;
}

void InventoryManager::edit_product(int id, const Product &updated) {
    if (!current_user) {
        throw std::runtime_error("Trying to edit product without being logged in");
    }

    if (!current_user->has_permission(Permission::ManageProducts)) {
        throw std::runtime_error("User doesn't have permission to edit products");
    }

    Product *product = find_product(id);
    if (!product) {
        std::stringstream msg;
        msg << "Failed to find product with an id of " << id;
        throw std::runtime_error(msg.str().c_str());
    }

    if (updated.get_name().empty()) {
        throw std::runtime_error("Product name can't be empty");
    }

     if (updated.get_name().find(',') != std::string::npos) {
        throw std::runtime_error("Product name can't contain a comma");
    }

    if (!(updated.get_cost_price() >= 0)) {
        throw std::runtime_error("Cost price can't be negative");
    }

    if (!(updated.get_base_sell_price() >= 0)) {
        throw std::runtime_error("Base sell price can't be negative");
    }

    if (!(updated.get_quantity() >= 0)) {
        throw std::runtime_error("Quantity can't be negative");
    }

    if (updated.get_supplier_id() != -1 && !find_supplier(updated.get_supplier_id())) {
        throw std::runtime_error("Supplier doesn't exist");
    }

    // Overwrites all fields with the update product, but keeps the same id
    *product = updated;
    product->set_id(id);
}

void InventoryManager::remove_product(int id) {
    if (!current_user) {
        throw std::runtime_error("Trying to remove product without being logged in");
    }

    if (!current_user->has_permission(Permission::ManageProducts)) {
        throw std::runtime_error("User doesn't have permission to remove products");
    }

    // Search by index because vector::erase needs an iterator/position, not a value.
    // products.size() is used as a not found value, since it's never a valid index.
    size_t product_index = products.size();
    for (size_t i = 0; i < products.size(); i++) {
        Product *product = &products[i];
        if (product->get_id() == id) {
            product_index = i;
            break;
        }
    }
    
    if (product_index >= products.size()) {
        std::stringstream msg;
        msg << "Failed to find product with an id of " << id;
        throw std::runtime_error(msg.str().c_str());
    }

    products.erase(products.begin() + product_index);
}

void InventoryManager::print_products(std::ostream &stream) const {
    if (!current_user) {
        throw std::runtime_error("Trying to view products without being logged in");
    }

    if (!current_user->has_permission(Permission::ViewProducts)) {
        throw std::runtime_error("User doesn't have permission to view products");
    }

    if (products.empty()) {
        stream << "No products\n";
    }
    
    for (const Product &product : products) {
        stream << product << "\n";
    }
}

void InventoryManager::print_suppliers(std::ostream &stream) const {
    if (!current_user) {
        throw std::runtime_error("Trying to view suppliers without being logged in");
    }

    if (!current_user->has_permission(Permission::ManageSuppliers)) {
        throw std::runtime_error("User doesn't have permission to view suppliers");
    }

    if (suppliers.empty()) {
        stream << "No suppliers\n";
    }

    for (const Supplier &supplier : suppliers) {
        stream << supplier << "\n";
    }
}

void InventoryManager::print_sales(std::ostream &stream) const {
    if (!current_user) {
        throw std::runtime_error("Trying to view sales without being logged in");
    }

    if (!current_user->has_permission(Permission::ViewReport)) {
        throw std::runtime_error("User doesn't have permission to view sales");
    }

    if (sales.empty()) {
        stream << "No sales\n";
    }

    for (const Sale &sale : sales) {
        stream << sale << "\n";
    }
}

void InventoryManager::add_supplier(const std::string &name, const std::string &phone) {
    if (!current_user) {
        throw std::runtime_error("Trying to add supplier without being logged in");
    }

    if (!current_user->has_permission(Permission::ManageSuppliers)) {
        throw std::runtime_error("User doesn't have permission to add suppliers");
    }

    if (name.empty()) {
        throw std::runtime_error("Supplier name can't be empty");
    }

    if (phone.empty()) {
        throw std::runtime_error("Supplier phone can't be empty");
    }

    // Commas would break the comma separated data file
    if (name.find(',') != std::string::npos || phone.find(',') != std::string::npos) {
        throw std::runtime_error("Supplier name and phone can't contain a comma");
    }
    
    Supplier supplier(next_supplier_id, name, phone);
    suppliers.push_back(supplier);
    next_supplier_id++;
}

void InventoryManager::remove_and_unlink_supplier(int id) {
    if (!current_user) {
        throw std::runtime_error("Trying to remove supplier without being logged in");
    }

    if (!current_user->has_permission(Permission::ManageSuppliers)) {
        throw std::runtime_error("User doesn't have permission to remove suppliers");
    }

    size_t supplier_index = suppliers.size();
    for (size_t i = 0; i < suppliers.size(); i++) {
        Supplier *supplier = &suppliers[i];
        if (supplier->get_id() == id) {
            supplier_index = i;
            break;
        }
    }

    if (supplier_index >= suppliers.size()) {
        std::stringstream msg;
        msg << "Failed to find supplier with an id of " << id;
        throw std::runtime_error(msg.str().c_str());
    }

    // A product must never point to a supplier that no longer exists,
    // so reset those references to -1 (no supplier) before deleting.
    for (Product &product : products) {
        if (product.get_supplier_id() == id) {
            product.set_supplier_id(-1);
        }
    }

    suppliers.erase(suppliers.begin() + supplier_index);
}

void InventoryManager::link_supplier(int product_id, int supplier_id) {
    if (!current_user) {
        throw std::runtime_error("Trying to link supplier without being logged in");
    }

    if (!current_user->has_permission(Permission::ManageSuppliers)) {
        throw std::runtime_error("User doesn't have permission to link suppliers");
    }

    Product *product = find_product(product_id);
    if (!product) {
        std::stringstream msg;
        msg << "Failed to find product with an id of " << product_id;
        throw std::runtime_error(msg.str().c_str());
    }

    Supplier *supplier = find_supplier(supplier_id);
    if (!supplier) {
        std::stringstream msg;
        msg << "Failed to find supplier with an id of " << supplier_id;
        throw std::runtime_error(msg.str().c_str());
    }

    product->set_supplier_id(supplier->get_id());
}

double InventoryManager::get_global_discount() const {
    return global_discount;
}

void InventoryManager::set_global_discount(double global_discount) {
    if (!current_user) {
        throw std::runtime_error("Trying to set discount without being logged in");
    }

    if (!current_user->has_permission(Permission::SetDiscount)) {
        throw std::runtime_error("User doesn't have permission to set the discount");
    }

    if (!(global_discount >= 0 && global_discount <= 100)) {
        throw std::runtime_error("Discount must be between 0 and 100");
    }
    
    this->global_discount = global_discount;
}

double InventoryManager::get_final_price(const Product &product) const {
    // discount is stored as a percent (0-100), so 20 becomes 0.20 and the price is scaled by 0.80
    double base_sell_price  = product.get_base_sell_price();
    double discount_percent = global_discount / 100.0;
    double final_price      = base_sell_price * (1.0 - discount_percent);
    return final_price;
}

void InventoryManager::register_sale(int product_id, double quantity) {
     if (!current_user) {
        throw std::runtime_error("Trying to register sale without being logged in");
    }

    if (!current_user->has_permission(Permission::RegisterSale)) {
        throw std::runtime_error("User doesn't have permission to register a sale");
    }

    if (!(quantity > 0)) {
        throw std::runtime_error("Sale quantity must be greater than zero");
    }

    Product *product = find_product(product_id);
    if (!product) {
        std::stringstream msg;
        msg << "Failed to find product with an id of " << product_id;
        throw std::runtime_error(msg.str().c_str());
    }

    if (product->get_quantity() < quantity) {
        std::stringstream msg;
        msg << "Can't sell " << quantity << " of " << product->get_name() << " because there's not enough in stock";
        throw std::runtime_error(msg.str().c_str());
    }

    // Snapshot the current cost, final price and discount into the Sale (see sale.h).
    Sale sale(next_sale_id, product_id, quantity, product->get_cost_price(), get_final_price(*product), global_discount, current_user->get_username());
    sales.push_back(sale);
    next_sale_id += 1;
    product->decrease_quantity(quantity); // stock was already checked above, so this can't go negative
}

Report InventoryManager::generate_report() const {
    if (!current_user) {
        throw std::runtime_error("Trying to view the report without being logged in");
    }

    if (!current_user->has_permission(Permission::ViewReport)) {
        throw std::runtime_error("User doesn't have permission to view the report");
    }
    
    Report result = {};
    result.current_discount = global_discount;
    
    for (const Sale &sale : sales) {
        result.num_sales       += 1;
        result.total_revenue   += sale.get_revenue();
        result.total_profit    += sale.get_profit();
    }
    
    return result;
}

User *InventoryManager::login(const std::string &username, const std::string &password) {
    for (size_t i = 0; i < users.size(); i++) {
        User *user = users[i];
        if (user->get_username() == username && user->check_password(password)) {
            current_user = user;
            return user;
        }
    }

    // Failed login clears the previous session, so nobody stays logged in by accident
    current_user = nullptr;
    return nullptr;
}

void InventoryManager::logout() {
    // Without this, current_user would keep pointing at the previous user, and any
    // manager call made after logging out would still pass the permission checks.
    current_user = nullptr;
}

void InventoryManager::add_user(User *user) {
    if (!user) {
        throw std::runtime_error("Trying to add NULL user");
    }

    // The manager owns the users (stored as raw pointers), which is why every failing
    // path deletes `user` before throwing: otherwise the memory would leak.
    
    if (!current_user) {
        delete user;
        throw std::runtime_error("Trying to add user without being logged in");
    }

    if (!current_user->has_permission(Permission::ManageUsers)) {
        delete user;
        throw std::runtime_error("User doesn't have permission to add other users");
    }

    if (user->get_username().empty()) {
        delete user;
        throw std::runtime_error("Username can't be empty");
    }

    if (user->get_username().find(',') != std::string::npos) {
        delete user;
        throw std::runtime_error("Username can't contain a comma");
    }

    for (const User *existing : users) {
        if (existing->get_username() == user->get_username()) {
            delete user;
            throw std::runtime_error("A user with that username already exists");
        }
    }
    
    users.push_back(user);
}

void InventoryManager::load_all() {
    load_suppliers();
    load_products();
    load_sales();
    load_discount();
    load_users();
}

void InventoryManager::save_all() const {
    if (!data_directory.empty()) {
        std::filesystem::create_directories(data_directory);
    }
    
    save_products();
    save_suppliers();
    save_sales();
    save_discount();
    save_users();
}

Product *InventoryManager::find_product(int id) {
    for (size_t i = 0; i < products.size(); i++) {
        Product *product = &products[i];
        if (product->get_id() == id) {
            return product;
        }
    }
    return nullptr;
}

Supplier *InventoryManager::find_supplier(int id) {
    for (size_t i = 0; i < suppliers.size(); i++) {
        Supplier *supplier = &suppliers[i];
        if (supplier->get_id() == id) {
            return supplier;
        }
    }
    return nullptr;
}

void InventoryManager::save_products() const {
    // Write to a temporary file first and only replace the real one when the write is finished.
    // If the program crashes mid-write, the old products.csv is still intact.
    const std::string path     = make_path("products.csv");
    const std::string tmp_path = path + ".tmp";
    
    std::ofstream file(tmp_path);
    file.precision(10); // significant digits for doubles, the default (6) would silently lose precision. just in case the default is not enough
    for (const Product &product : products) {
        file << product.get_id() << "," <<
            product.get_name() << "," <<
            product.get_cost_price() << "," <<
            product.get_base_sell_price() << "," <<
            product.get_quantity() << "," <<
            product.get_supplier_id() << "\n";
    }
    file.close(); // flush everything to disk before renaming
    std::remove(path.c_str()); // rename() can't overwrite an existing file on every platform
    std::rename(tmp_path.c_str(), path.c_str());
}

void InventoryManager::save_suppliers() const {
    const std::string path     = make_path("suppliers.csv");
    const std::string tmp_path = path + ".tmp";
    
    std::ofstream file(tmp_path);
    file.precision(10);
    for (const Supplier &supplier : suppliers) {
        file << supplier.get_id() << "," <<
            supplier.get_name() << "," <<
            supplier.get_phone() << "\n";
    }
    file.close();
    std::remove(path.c_str());
    std::rename(tmp_path.c_str(), path.c_str());
}

void InventoryManager::save_sales() const {
    const std::string path     = make_path("sales.csv");
    const std::string tmp_path = path + ".tmp";
    
    std::ofstream file(tmp_path);
    file.precision(10);
    for (const Sale &sale : sales) {
        file << sale.get_id() << "," <<
            sale.get_product_id() << "," <<
            sale.get_quantity() << "," <<
            sale.get_unit_cost() << "," <<
            sale.get_unit_price_final() << "," <<
            sale.get_discount_percent() << "," <<
            sale.get_cashier() << "\n";
    }
    file.close();
    std::remove(path.c_str());
    std::rename(tmp_path.c_str(), path.c_str());
}

void InventoryManager::save_discount() const {
    const std::string path     = make_path("discount.csv");
    const std::string tmp_path = path + ".tmp";
    
    std::ofstream file(tmp_path);
    file.precision(10);
    file << global_discount << "\n";
    file.close();
    std::remove(path.c_str());
    std::rename(tmp_path.c_str(), path.c_str());
}

void InventoryManager::save_users() const {
    const std::string path     = make_path("users.csv");
    const std::string tmp_path = path + ".tmp";
    
    std::ofstream file(tmp_path);
    file.precision(10);
    for (const User *user : users) {
        file << user->get_username() << "," <<
            user->get_password_hash() << "," <<
            user->get_role_name() << "\n";
    }
    file.close();
    std::remove(path.c_str());
    std::rename(tmp_path.c_str(), path.c_str());
}

void InventoryManager::load_products() {
    std::ifstream file(make_path("products.csv"));
    products.clear();
    next_product_id = 0;

    std::string line;
    int line_number = 0;
    while (std::getline(file, line)) {
        line_number++;

        // Files written on Windows end lines with "\r\n". getline only removes the '\n',
        // so drop the leftover '\r' or it ends up inside the last field.
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        
        if (line.empty()) {
            continue;
        }

        try {
            // Each line is "id,name,cost,sell,quantity,supplier". A stringstream lets us
            // use getline with ',' as the delimiter to split the line into fields.
            std::stringstream row(line);
            std::string id, name, cost_price, base_sell_price, quantity, supplier_id;
            std::getline(row, id, ',');
            std::getline(row, name, ',');
            std::getline(row, cost_price, ',');
            std::getline(row, base_sell_price, ',');
            std::getline(row, quantity, ',');
            std::getline(row, supplier_id, ',');

            // stoi/stod throws if a field isn't a valid number
            int product_id_value  = std::stoi(id);
            double cost_value     = std::stod(cost_price);
            double sell_value     = std::stod(base_sell_price);
            double quantity_value = std::stod(quantity);
            int supplier_id_value = std::stoi(supplier_id);

            if (product_id_value < 0) {
                throw std::runtime_error("Product id can't be negative");
            }
            
            if (find_product(product_id_value)) {
                throw std::runtime_error("Duplicate product id");
            }
            
            if (name.empty()) {
                throw std::runtime_error("Product name can't be empty");
            }
            
            if (!(cost_value >= 0)) {
                throw std::runtime_error("Cost price can't be negative");
            }
            
            if (!(sell_value >= 0)) {
                throw std::runtime_error("Base sell price can't be negative");
            }
            
            if (!(quantity_value >= 0)) {
                throw std::runtime_error("Quantity can't be negative");
            }

            // Suppliers should already be loaded, so the reference can be verified
            if (supplier_id_value != -1 && !find_supplier(supplier_id_value)) {
                throw std::runtime_error("Supplier doesn't exist");
            }

            Product product(product_id_value, name, cost_value, sell_value, quantity_value, supplier_id_value);
            products.push_back(product);

            // Keep next_product_id one above the highest existing id, so new ids never collide
            if (product.get_id() >= next_product_id) {
                next_product_id = product.get_id() + 1;
            }
        } catch (const std::exception &e) {
            std::stringstream msg;
            msg << "products.csv, line " << line_number << ": " << e.what();
            throw std::runtime_error(msg.str().c_str());
        }
    }
}

void InventoryManager::load_suppliers() {
    std::ifstream file(make_path("suppliers.csv"));
    suppliers.clear();
    next_supplier_id = 0;

    std::string line;
    int line_number = 0;
    while (std::getline(file, line)) {
        line_number++;

        // Files written on Windows end lines with "\r\n". getline only removes the '\n',
        // so drop the leftover '\r' or it ends up inside the last field.
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        
        if (line.empty()) {
            continue;
        }

        // Any failure while parsing or validating this row is rethrown with the
        // file name and line number, so a corrupted file is easy to locate.
        try {
            std::stringstream row(line);
            std::string id, name, phone;
            std::getline(row, id, ',');
            std::getline(row, name, ',');
            std::getline(row, phone, ',');

            // stoi throws on non-numeric or empty fields
            int supplier_id = std::stoi(id);
            if (supplier_id < 0) {
                throw std::runtime_error("Supplier id can't be negative");
            }
            
            if (find_supplier(supplier_id)) {
                throw std::runtime_error("Duplicate supplier id");
            }
            
            if (name.empty()) {
                throw std::runtime_error("Supplier name can't be empty");
            }
            
            if (phone.empty()) {
                throw std::runtime_error("Supplier phone can't be empty");
            }

            Supplier supplier(supplier_id, name, phone);
            suppliers.push_back(supplier);

            if (supplier.get_id() >= next_supplier_id) {
                next_supplier_id = supplier.get_id() + 1;
            }
        } catch (const std::exception &e) {
            std::stringstream msg;
            msg << "suppliers.csv, line " << line_number << ": " << e.what();
            throw std::runtime_error(msg.str().c_str());
        }
    }    
}

void InventoryManager::load_sales() {
    std::ifstream file(make_path("sales.csv"));
    sales.clear();
    next_sale_id = 0;

    std::string line;
    int line_number = 0;
    while (std::getline(file, line)) {
        line_number++;

        // Files written on Windows end lines with "\r\n". getline only removes the '\n',
        // so drop the leftover '\r' or it ends up inside the last field.
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        
        if (line.empty()) {
            continue;
        }
        
        try {
            std::stringstream row(line);
            std::string id, product_id, quantity, unit_cost, unit_price_final, discount_percent, cashier;
            std::getline(row, id, ',');
            std::getline(row, product_id, ',');
            std::getline(row, quantity, ',');
            std::getline(row, unit_cost, ',');
            std::getline(row, unit_price_final, ',');
            std::getline(row, discount_percent, ',');
            std::getline(row, cashier, ',');

            int sale_id_value     = std::stoi(id);
            int product_id_value  = std::stoi(product_id);
            double quantity_value = std::stod(quantity);
            double cost_value     = std::stod(unit_cost);
            double price_value    = std::stod(unit_price_final);
            double discount_value = std::stod(discount_percent);
            
            if (sale_id_value < 0) {
                throw std::runtime_error("Sale id can't be negative");
            }
            
            if (product_id_value < 0) {
                throw std::runtime_error("Sale product id can't be negative");
            }

            for (const Sale &existing : sales) {
                if (existing.get_id() == sale_id_value) {
                    throw std::runtime_error("Duplicate sale id");
                }
            }

            if (!(quantity_value > 0)) {
                throw std::runtime_error("Sale quantity must be greater than zero");
            }

            if (!(cost_value >= 0)) {
                throw std::runtime_error("Unit cost can't be negative");
            }

            if (!(price_value >= 0)) {
                throw std::runtime_error("Final unit price can't be negative");
            }

            if (!(discount_value >= 0 && discount_value <= 100)) {
                throw std::runtime_error("Discount must be between 0 and 100");
            }
            
            if (cashier.empty()) {
                throw std::runtime_error("Cashier name can't be empty");
            }
            
            // The product id is deliberately NOT checked against the products list:
            // a product can be removed later while its past sales stay in the history.
            Sale sale(sale_id_value, product_id_value, quantity_value, cost_value, price_value, discount_value, cashier);
            sales.push_back(sale);

            if (sale.get_id() >= next_sale_id) {
                next_sale_id = sale.get_id() + 1;
            }
        } catch (const std::exception &e) {
            std::stringstream msg;
            msg << "sales.csv, line " << line_number << ": " << e.what();
            throw std::runtime_error(msg.str().c_str());
        }
    }
}

void InventoryManager::load_discount() {
    std::ifstream file(make_path("discount.csv"));
    global_discount = 0.0; // default when the file doesn't exist yet or is invalid

    // No file yet (first run): keep the default to 0
    if (!file) {
        return;
    }
    
    double value = 0.0;
    // A file that exists but holds garbage or an out-of-range value is an error
    if (!(file >> value) || !(value >= 0 && value <= 100)) {
        throw std::runtime_error("discount.csv: discount must be a number between 0 and 100");
    }
    global_discount = value;
}

void InventoryManager::load_users() {
    // Users are raw owning pointers, so delete the old ones before clearing the vector
    // (clear() alone would leak them).
    std::ifstream file(make_path("users.csv"));
    for (size_t i = 0; i < users.size(); i++) {
        delete users[i];
        users[i] = nullptr;
    }
    users.clear();

    std::string line;
    int line_number = 0;
    while (std::getline(file, line)) {
        line_number++;

        // Files written on Windows end lines with "\r\n". getline only removes the '\n',
        // so drop the leftover '\r' or it ends up inside the last field.
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        
        if (line.empty()) {
            continue;
        }
        
        try {
            std::stringstream row(line);
            std::string username, password_hash, role;
            std::getline(row, username, ',');
            std::getline(row, password_hash, ',');
            std::getline(row, role, ',');

            if (username.empty()) {
                throw std::runtime_error("Username can't be empty");
            }
            
            for (const User *existing : users) {
                if (existing->get_username() == username) {
                    throw std::runtime_error("Duplicate username");
                }
            }

            // Parse the hash before allocating the user: stoull throws on bad input,
            // and a user created earlier would leak.
            size_t hash_value = std::stoull(password_hash);

            User *user = nullptr;
            if (role == "Admin") {
                user = new Admin();
            } else if (role == "Cashier") {
                user = new Cashier();
            } else if (role == "Warehouse Worker") {
                user = new WarehouseWorker();
            } else {
                throw std::runtime_error("Unknown role");
            }
            user->set_username(username);
            user->set_password_hash(hash_value);
            users.push_back(user);
        } catch (const std::exception &e) {
            std::stringstream msg;
            msg << "users.csv, line " << line_number << ": " << e.what();
            throw std::runtime_error(msg.str().c_str());
        }
    }

    // First run (no users.csv yet): create a default account so someone can log in
    if (users.empty()) {
        users.push_back(new Admin("admin", "admin"));
    }
}

std::string InventoryManager::make_path(const std::string &filename) const {
    if (data_directory.empty()) {
        return filename;
    }

    char last = data_directory.back();
    if (last == '/' || last == '\\') {
        return data_directory + filename;
    }
    return data_directory + "/" + filename;
}
