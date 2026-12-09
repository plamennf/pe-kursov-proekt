#include "sale.h"

#include <ostream>

Sale::Sale()
    : id(-1), product_id(-1), quantity(0.0), unit_cost(0.0), unit_price_final(0.0), discount_percent(0.0), cashier("") {
    
}

Sale::Sale(int id, int product_id, double quantity, double unit_cost, double unit_price_final, double discount_percent, const std::string &cashier)
    : id(id), product_id(product_id), quantity(quantity), unit_cost(unit_cost), unit_price_final(unit_price_final), discount_percent(discount_percent), cashier(cashier) {
    
}

double Sale::get_revenue() const {
    return unit_price_final * quantity;
}

double Sale::get_profit() const {
    return (unit_price_final - unit_cost) * quantity;
}

int Sale::get_id() const {
    return id;
}

void Sale::set_id(int id) {
    this->id = id;
}

int Sale::get_product_id() const {
    return product_id;
}

void Sale::set_product_id(int product_id) {
    this->product_id = product_id;
}

double Sale::get_quantity() const {
    return quantity;
}

void Sale::set_quantity(double quantity) {
    this->quantity = quantity;
}

double Sale::get_unit_cost() const {
    return unit_cost;
}

void Sale::set_unit_cost(double unit_cost) {
    this->unit_cost = unit_cost;
}

double Sale::get_unit_price_final() const {
    return unit_price_final;
}

void Sale::set_unit_price_final(double unit_price_final) {
    this->unit_price_final = unit_price_final;
}

double Sale::get_discount_percent() const {
    return discount_percent;
}

void Sale::set_discount_percent(double discount_percent) {
    this->discount_percent = discount_percent;
}

const std::string &Sale::get_cashier() const {
    return cashier;
}

void Sale::set_cashier(const std::string &cashier) {
    this->cashier = cashier;
}

std::ostream &operator<<(std::ostream &stream, const Sale &sale) {
    stream << "id: " << sale.id << ", product_id: " << sale.product_id << ", quantity: " << sale.quantity << ", unit_cost: " << sale.unit_cost << ", unit_price_final: " << sale.unit_price_final << ", discount_percent: " << sale.discount_percent << ", cashier: " << sale.cashier;
    return stream;
}
