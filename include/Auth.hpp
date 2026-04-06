#ifndef AUTH_HPP
#define AUTH_HPP

#include <optional>
#include <string>
#include <vector>

namespace sms {

enum class Role {
    Admin,
    Teacher,
    Student,
    Parent
};

struct User {
    std::string username;
    std::string password;
    Role role;
    std::optional<int> linkedStudentId;
};

class AuthenticationService {
public:
    AuthenticationService();

    [[nodiscard]] std::optional<User> login(const std::string& username, const std::string& password) const;
    [[nodiscard]] const std::vector<User>& getAllUsers() const;

private:
    std::vector<User> users_;
};

[[nodiscard]] std::string roleToString(Role role);

} // namespace sms

#endif
