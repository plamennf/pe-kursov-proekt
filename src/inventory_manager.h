#pragma once

#include <vector>
#include <string>

#include "user.h"
#include "product.h"
#include "supplier.h"
#include "sale.h"
#include "report.h"

class InventoryManager {
public:
    InventoryManager();
    InventoryManager(const std::string &data_directory);
    ~InventoryManager();
    InventoryManager(const InventoryManager &) = delete;
    InventoryManager &operator=(const InventoryManager &) = delete;
    
    void add_product(const std::string &name, double cost_price, double base_sell_price,  double quantity, int supplier_id = -1);
    void edit_product(int id, const Product &updated);
    void remove_product(int id);
    void print_products(std::ostream &stream) const;

    void add_supplier(const std::string &name, const std::string &phone);
    void remove_and_unlink_supplier(int id);
    void link_supplier(int product_id, int supplier_id);
    void print_suppliers(std::ostream &stream) const;
    
    double get_global_discount() const;
    void set_global_discount(double global_discount);

    double get_final_price(const Product &product) const;
    void register_sale(int product_id, double quantity);
    void print_sales(std::ostream &stream) const;
    
    Report generate_report() const;

    User *login(const std::string &username, const std::string &password);
    void logout();
    void add_user(User *user);
    
    void load_all();
    void save_all() const;
    
private:
    // Returns a pointer into the vector, or nullptr if not found.
    // These functions are private and the results from them are kept only in the
    // enclosing methods, because these pointers point to elements in the vector
    // and are not guaranteed to be stable, because when the vector needs to grow
    // it will reallocate the memory and the pointers will dangle.
    Product *find_product(int id);
    Supplier *find_supplier(int id);

    void load_products();
    void load_suppliers();
    void load_sales();
    void load_discount();
    void load_users();

    void save_products() const;
    void save_suppliers() const;
    void save_sales() const;
    void save_discount() const;
    void save_users() const;

    std::string make_path(const std::string &filename) const;
    
private:
    std::vector<Product> products;
    std::vector<Supplier> suppliers;
    std::vector<Sale> sales;
    std::vector<User *> users;
    User *current_user;
    double global_discount;
    int next_product_id;
    int next_supplier_id;
    int next_sale_id;
    std::string data_directory;
};
