#include "report.h"

std::ostream &operator<<(std::ostream &stream, const Report &report) {
    stream << "num_sales: " << report.num_sales << ", total_revenue: " << report.total_revenue << ", total_profit: " << report.total_profit << ", current_discount: " << report.current_discount;
    return stream;
}
