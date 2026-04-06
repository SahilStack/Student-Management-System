#include "Auth.hpp"
#include "Roles.hpp"
#include "StudentManager.hpp"
#include "Utils.hpp"

#include <iostream>
#include <vector>

int main() {
    using namespace sms;

    const std::string studentDataPath = "data/students.dat";
    const std::string requestLogPath = "data/requests.log";

    AuthenticationService authService;
    StudentManager studentManager(studentDataPath);
    studentManager.load();

    if (studentManager.getAllStudents().empty()) {
        studentManager.addStudent("Demo Student",
                                  "10",
                                  "A",
                                  "2008-04-16",
                                  Gender::Female,
                                  "Demo Address",
                                  "Demo Parent",
                                  "9999999999",
                                  "2020-06-01");
        studentManager.addPerformance(1, PerformanceRecord{"Mathematics", 88, "Good progress"});
        studentManager.save();
    }

    std::vector<std::string> classes = {
        "Nursery", "LKG", "UKG", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12"};
    std::vector<std::string> sections = {"A", "B", "C"};

    RoleMenuHandler menuHandler(studentManager, authService, classes, sections, requestLogPath);

    while (true) {
        utils::printHeader("Student Management System - Login");
        std::cout << "Enter 'exit' as username to quit.\n";
        const auto username = utils::readLine("Username: ");
        if (username == "exit") {
            break;
        }

        const auto password = utils::readLine("Password: ");
        const auto user = authService.login(username, password);
        if (!user.has_value()) {
            std::cout << "Invalid credentials.\n";
            continue;
        }

        std::cout << "Welcome, " << user->username << " (" << roleToString(user->role) << ")\n";
        menuHandler.launchMenu(*user);

        if (!studentManager.save()) {
            std::cerr << "Warning: failed to save student data.\n";
        }
    }

    std::cout << "Exiting Student Management System.\n";
    return 0;
}
