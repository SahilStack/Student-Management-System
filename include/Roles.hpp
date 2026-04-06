#ifndef ROLES_HPP
#define ROLES_HPP

#include "Auth.hpp"
#include "StudentManager.hpp"

#include <string>
#include <vector>

namespace sms {

class RoleMenuHandler {
public:
    RoleMenuHandler(StudentManager& studentManager,
                    const AuthenticationService& authenticationService,
                    std::vector<std::string>& classes,
                    std::vector<std::string>& sections,
                    const std::string& requestLogPath);

    void launchMenu(const User& user);

private:
    void adminMenu();
    void teacherMenu();
    void studentMenu(const User& user);
    void parentMenu(const User& user);

    void createClass();
    void createSection();
    void viewUsers() const;
    void systemSettingsPlaceholder() const;

    void addStudent();
    void updateStudent();
    void deleteStudent();
    void viewStudentsByClassSection() const;
    void addPerformance();

    void displayStudentProfile(const Student& student) const;

    StudentManager& studentManager_;
    const AuthenticationService& authService_;
    std::vector<std::string>& classes_;
    std::vector<std::string>& sections_;
    std::string requestLogPath_;
};

} // namespace sms

#endif
