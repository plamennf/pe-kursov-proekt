#pragma once

#include <string>

class Sale {
public:
    Sale();
    Sale(int id, int product_id, double quantity, double unit_cost, double unit_price_final, double discount_percent, const std::string &cashier);

    double get_revenue() const;
    double get_profit() const;

    int get_id() const;
    void set_id(int id);

    int get_product_id() const;
    void set_product_id(int product_id);

    double get_quantity() const;
    void set_quantity(double quantity);

    double get_unit_cost() const;
    void set_unit_cost(double unit_cost);

    double get_unit_price_final() const;
    void set_unit_price_final(double unit_price_final);

    double get_discount_percent() const;
    void set_discount_percent(double discount_percent);

    const std::string &get_cashier() const;
    void set_cashier(const std::string &cashier);
    
    friend std::ostream &operator<<(std::ostream &stream, const Sale &sale);

private:
    int id;
    int product_id;
    double quantity;
    // unit_cost and unit_price_final are copied from the product at the moment of sale,
    // so later price or discount changes don't rewrite the history and the reports.
    double unit_cost;
    double unit_price_final;
    double discount_percent;
    std::string cashier;
};
