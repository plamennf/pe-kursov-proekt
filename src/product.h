#pragma once

#include <string>

class Product {
public:
    Product();
    Product(int id, const std::string &name, double cost_price, double base_sell_price,  double quantity, int supplier_id = -1);

    int get_id() const;
    void set_id(int id);

    const std::string &get_name() const;
    void set_name(const std::string &name);

    double get_cost_price() const;
    void set_cost_price(double cost_price);

    double get_base_sell_price() const;
    void set_base_sell_price(double base_sell_price);

    double get_quantity() const;
    void set_quantity(double quantity);

    void increase_quantity(double amount = 1);
    void decrease_quantity(double amount = 1);

    int get_supplier_id() const;
    void set_supplier_id(int supplier_id);

    friend std::ostream &operator<<(std::ostream &stream, const Product &product);
    
private:
    int id;
    std::string name;
    double cost_price;
    double base_sell_price;
    double quantity;
    int supplier_id;
};
