#include "user.h"

#include <ostream>

// FNV-1a: a simple hash with the same result on every compiler and platform,
// unlike std::hash, whose algorithm is implementation-defined.
static size_t hash_password(const std::string &password) {
    unsigned long long hash = 14695981039346656037ULL; // FNV offset basis
    for (unsigned char c : password) {
        hash ^= c;
        hash *= 1099511628211ULL;                      // FNV prime
    }
    return static_cast<size_t>(hash);
}

User::User() : username(""), password_hash(0) {
    
}

User::User(const std::string &username, const std::string &password)
    : username(username) {
    set_password(password);
}

const std::string &User::get_username() const {
    return username;
}

void User::set_username(const std::string &username) {
    this->username = username;
}

size_t User::get_password_hash() const {
    return password_hash;
}

void User::set_password(const std::string &password) {
    password_hash = hash_password(password);
}

void User::set_password_hash(size_t password_hash) {
    this->password_hash = password_hash;
}

bool User::check_password(const std::string &password) const {
    size_t password_hash_to_check = hash_password(password);
    return password_hash == password_hash_to_check;
}

std::ostream &operator<<(std::ostream &stream, const User &user) {
    stream << "username: " << user.username << ", password_hash: " << user.password_hash;
    return stream;
}
