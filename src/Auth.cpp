#include "Auth.hpp"

namespace sms {

AuthenticationService::AuthenticationService()
    : users_({
          {"admin", "admin123", Role::Admin, std::nullopt},
          {"teacher", "teach123", Role::Teacher, std::nullopt},
          {"student", "stud123", Role::Student, 1},
          {"parent", "parent123", Role::Parent, 1},
      }) {}

std::optional<User> AuthenticationService::login(const std::string& username, const std::string& password) const {
    for (const auto& user : users_) {
        if (user.username == username && user.password == password) {
            return user;
        }
    }
    return std::nullopt;
}

const std::vector<User>& AuthenticationService::getAllUsers() const {
    return users_;
}

std::string roleToString(const Role role) {
    switch (role) {
        case Role::Admin:
            return "Admin";
        case Role::Teacher:
            return "Teacher";
        case Role::Student:
            return "Student";
        case Role::Parent:
            return "Parent";
        default:
            return "Unknown";
    }
}

} // namespace sms
