#include "product.h"

#include <exception>
#include <ostream>

Product::Product()
    : id(-1), name(""), cost_price(0.0), base_sell_price(0.0), quantity(0.0), supplier_id(-1) {
    
}

Product::Product(int id, const std::string &name, double cost_price, double base_sell_price,  double quantity, int supplier_id)
    : id(id), name(name), cost_price(cost_price), base_sell_price(base_sell_price), quantity(quantity), supplier_id(supplier_id) {
    
}

int Product::get_id() const {
    return id;
}

void Product::set_id(int id) {
    this->id = id;
}

const std::string &Product::get_name() const {
    return name;
}

void Product::set_name(const std::string &name) {
    this->name = name;
}

double Product::get_cost_price() const {
    return cost_price;
}

void Product::set_cost_price(double cost_price) {
    this->cost_price = cost_price;
}

double Product::get_base_sell_price() const {
    return base_sell_price;
}

void Product::set_base_sell_price(double base_sell_price) {
    this->base_sell_price = base_sell_price;
}

double Product::get_quantity() const {
    return quantity;
}

void Product::set_quantity(double quantity) {
    this->quantity = quantity;
}

void Product::increase_quantity(double amount) {
    set_quantity(get_quantity() + amount);
}

void Product::decrease_quantity(double amount) {
    set_quantity(get_quantity() - amount);
}

int Product::get_supplier_id() const {
    return supplier_id;
}

void Product::set_supplier_id(int supplier_id) {
    this->supplier_id = supplier_id;
}

std::ostream &operator<<(std::ostream &stream, const Product &product) {
    stream << "id: " << product.id << ", name: " << product.name << ", cost_price: " << product.cost_price << ", base_sell_price: " << product.base_sell_price << ", quantity: " << product.quantity << ", supplier_id: " << product.supplier_id;
    return stream;
}
