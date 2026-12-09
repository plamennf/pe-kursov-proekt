#pragma once

#include <string>

class Supplier {
public:
    Supplier();
    Supplier(int id, const std::string &name, const std::string &phone);

    int get_id() const;
    void set_id(int id);

    const std::string &get_name() const;
    void set_name(const std::string &name);

    const std::string &get_phone() const;
    void set_phone(const std::string &phone);

    friend std::ostream &operator<<(std::ostream &stream, const Supplier &supplier);
    
private:
    int id;
    std::string name;
    std::string phone;
};
