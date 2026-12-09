#pragma once

#include "user.h"

class Cashier : public User {
public:
    Cashier();
    Cashier(const std::string &username, const std::string &password);

    const char *get_role_name() const override;
    bool has_permission(Permission permission) const override;
    void show_menu(InventoryManager &manager) override;
};
