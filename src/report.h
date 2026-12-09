#pragma once

#include <ostream>

struct Report {
    int num_sales;
    double total_revenue;
    double total_profit;
    double current_discount;
};

std::ostream &operator<<(std::ostream &stream, const Report &report);
