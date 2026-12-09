#pragma once

#include "permission.h"

#include <string>

class InventoryManager;

class User {
public:
    User();
    User(const std::string &username, const std::string &password);
    virtual ~User() = default;

    const std::string &get_username() const;
    void set_username(const std::string &username);

    size_t get_password_hash() const;
    void set_password(const std::string &password);
    void set_password_hash(size_t password_hash);

    bool check_password(const std::string &password) const;

    virtual const char *get_role_name() const = 0;
    virtual bool has_permission(Permission permission) const = 0;
    virtual void show_menu(InventoryManager &manager) = 0;
    
    friend std::ostream &operator<<(std::ostream &stream, const User &user);
    
private:
    std::string username;
    size_t password_hash;
};
