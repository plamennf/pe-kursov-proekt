#include "supplier.h"

#include <ostream>

Supplier::Supplier() : id(-1), name(""), phone("") {
    
}

Supplier::Supplier(int id, const std::string &name, const std::string &phone)
    : id(id), name(name), phone(phone) {
    
}

int Supplier::get_id() const {
    return id;
}

void Supplier::set_id(int id) {
    this->id = id;
}

const std::string &Supplier::get_name() const {
    return name;
}

void Supplier::set_name(const std::string &name) {
    this->name = name;
}

const std::string &Supplier::get_phone() const {
    return phone;
}

void Supplier::set_phone(const std::string &phone) {
    this->phone = phone;
}

std::ostream &operator<<(std::ostream &stream, const Supplier &supplier) {
    stream << "id: " << supplier.id << ", name: " << supplier.name << ", phone: " << supplier.phone;
    return stream;
}
