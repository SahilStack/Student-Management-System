#include "Roles.hpp"

#include "FileManager.hpp"
#include "Utils.hpp"

#include <iostream>

namespace sms {

RoleMenuHandler::RoleMenuHandler(StudentManager& studentManager,
                                 const AuthenticationService& authenticationService,
                                 std::vector<std::string>& classes,
                                 std::vector<std::string>& sections,
                                 const std::string& requestLogPath)
    : studentManager_(studentManager),
      authService_(authenticationService),
      classes_(classes),
      sections_(sections),
      requestLogPath_(requestLogPath) {}

void RoleMenuHandler::launchMenu(const User& user) {
    switch (user.role) {
        case Role::Admin:
            adminMenu();
            break;
        case Role::Teacher:
            teacherMenu();
            break;
        case Role::Student:
            studentMenu(user);
            break;
        case Role::Parent:
            parentMenu(user);
            break;
    }
}

void RoleMenuHandler::adminMenu() {
    while (true) {
        utils::printHeader("Admin Menu");
        std::cout << "1. Create Class\n";
        std::cout << "2. Create Section\n";
        std::cout << "3. View All Users\n";
        std::cout << "4. System Settings\n";
        std::cout << "0. Logout\n";

        const int choice = utils::readInt("Choose an option: ");
        switch (choice) {
            case 1:
                createClass();
                break;
            case 2:
                createSection();
                break;
            case 3:
                viewUsers();
                break;
            case 4:
                systemSettingsPlaceholder();
                break;
            case 0:
                return;
            default:
                std::cout << "Invalid choice.\n";
        }
    }
}

void RoleMenuHandler::teacherMenu() {
    while (true) {
        utils::printHeader("Teacher Menu");
        std::cout << "1. Add Student\n";
        std::cout << "2. Update Student\n";
        std::cout << "3. Delete Student\n";
        std::cout << "4. View Students By Class/Section\n";
        std::cout << "5. Add Performance\n";
        std::cout << "6. Search Student By Name\n";
        std::cout << "0. Logout\n";

        const int choice = utils::readInt("Choose an option: ");
        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                updateStudent();
                break;
            case 3:
                deleteStudent();
                break;
            case 4:
                viewStudentsByClassSection();
                break;
            case 5:
                addPerformance();
                break;
            case 6: {
                const auto query = utils::readLine("Enter name keyword: ");
                const auto matches = studentManager_.searchByName(query);
                std::cout << "Found " << matches.size() << " student(s).\n";
                for (const auto& student : matches) {
                    displayStudentProfile(student);
                }
                break;
            }
            case 0:
                return;
            default:
                std::cout << "Invalid choice.\n";
        }
    }
}

void RoleMenuHandler::studentMenu(const User& user) {
    utils::printHeader("Student Menu");
    if (!user.linkedStudentId.has_value()) {
        std::cout << "No student profile linked to this account.\n";
        return;
    }

    const auto student = studentManager_.getStudentById(*user.linkedStudentId);
    if (!student.has_value()) {
        std::cout << "No student data found.\n";
        return;
    }

    displayStudentProfile(*student);
}

void RoleMenuHandler::parentMenu(const User& user) {
    while (true) {
        utils::printHeader("Parent Menu");
        std::cout << "1. View Child Profile\n";
        std::cout << "2. View Child Performance\n";
        std::cout << "3. Request Detail Update\n";
        std::cout << "0. Logout\n";

        const int choice = utils::readInt("Choose an option: ");
        if (!user.linkedStudentId.has_value()) {
            std::cout << "No child linked to this account.\n";
            return;
        }

        const auto student = studentManager_.getStudentById(*user.linkedStudentId);
        if (!student.has_value()) {
            std::cout << "No child profile found.\n";
            return;
        }

        switch (choice) {
            case 1:
                displayStudentProfile(*student);
                break;
            case 2:
                std::cout << "Performance Records:\n";
                for (const auto& [subject, marks, remarks] : student->getPerformance()) {
                    std::cout << "- " << subject << ": " << marks << " (" << remarks << ")\n";
                }
                break;
            case 3: {
                const auto request = utils::readLine("Enter your update request: ");
                const std::string logEntry = utils::currentTimestamp() + " | parent=" + user.username +
                                             " | student_id=" + std::to_string(student->getId()) +
                                             " | request=" + request;
                if (FileManager::appendRequestLog(requestLogPath_, logEntry)) {
                    std::cout << "Request submitted successfully.\n";
                } else {
                    std::cout << "Failed to write request log.\n";
                }
                break;
            }
            case 0:
                return;
            default:
                std::cout << "Invalid choice.\n";
        }
    }
}

void RoleMenuHandler::createClass() {
    const auto className = utils::readLine("Enter class name (Nursery-12): ");
    if (className.empty()) {
        std::cout << "Class cannot be empty.\n";
        return;
    }
    classes_.push_back(className);
    std::cout << "Class added: " << className << '\n';
}

void RoleMenuHandler::createSection() {
    const auto section = utils::readLine("Enter section (A/B/C...): ");
    if (section.empty()) {
        std::cout << "Section cannot be empty.\n";
        return;
    }
    sections_.push_back(section);
    std::cout << "Section added: " << section << '\n';
}

void RoleMenuHandler::viewUsers() const {
    std::cout << "Registered Demo Users:\n";
    for (const auto& user : authService_.getAllUsers()) {
        std::cout << "- " << user.username << " [" << roleToString(user.role) << "]\n";
    }
}

void RoleMenuHandler::systemSettingsPlaceholder() const {
    std::cout << "System settings module is a placeholder in this prototype.\n";
}

void RoleMenuHandler::addStudent() {
    utils::printHeader("Add Student");
    const auto fullName = utils::readLine("Full name: ");
    const auto studentClass = utils::readLine("Class: ");
    const auto section = utils::readLine("Section: ");
    const auto dob = utils::readLine("DOB (YYYY-MM-DD): ");
    const auto genderInput = utils::readLine("Gender (Male/Female/Other): ");
    const auto address = utils::readLine("Address: ");
    const auto parentName = utils::readLine("Parent name: ");
    const auto phone = utils::readLine("Phone number: ");
    const auto admissionDate = utils::readLine("Admission date (YYYY-MM-DD): ");

    const auto student = studentManager_.addStudent(
        fullName,
        studentClass,
        section,
        dob,
        stringToGender(genderInput),
        address,
        parentName,
        phone,
        admissionDate);

    std::cout << "Student added with ID: " << student.getId() << '\n';
}

void RoleMenuHandler::updateStudent() {
    const int id = utils::readInt("Enter student ID to update: ");
    const auto current = studentManager_.getStudentById(id);
    if (!current.has_value()) {
        std::cout << "Student not found.\n";
        return;
    }

    Student updated = *current;
    std::cout << "Leave field blank to keep existing value.\n";

    const auto fullName = utils::readLine("Full name [" + updated.getFullName() + "]: ");
    if (!fullName.empty()) {
        updated.setFullName(fullName);
    }

    const auto studentClass = utils::readLine("Class [" + updated.getStudentClass() + "]: ");
    if (!studentClass.empty()) {
        updated.setStudentClass(studentClass);
    }

    const auto section = utils::readLine("Section [" + updated.getSection() + "]: ");
    if (!section.empty()) {
        updated.setSection(section);
    }

    const auto dob = utils::readLine("DOB [" + updated.getDob() + "]: ");
    if (!dob.empty()) {
        updated.setDob(dob);
    }

    const auto gender = utils::readLine("Gender [" + genderToString(updated.getGender()) + "]: ");
    if (!gender.empty()) {
        updated.setGender(stringToGender(gender));
    }

    const auto address = utils::readLine("Address [" + updated.getAddress() + "]: ");
    if (!address.empty()) {
        updated.setAddress(address);
    }

    const auto parentName = utils::readLine("Parent name [" + updated.getParentName() + "]: ");
    if (!parentName.empty()) {
        updated.setParentName(parentName);
    }

    const auto phone = utils::readLine("Phone [" + updated.getPhoneNumber() + "]: ");
    if (!phone.empty()) {
        updated.setPhoneNumber(phone);
    }

    const auto admissionDate = utils::readLine("Admission date [" + updated.getAdmissionDate() + "]: ");
    if (!admissionDate.empty()) {
        updated.setAdmissionDate(admissionDate);
    }

    if (studentManager_.updateStudent(id, updated)) {
        std::cout << "Student updated successfully.\n";
    } else {
        std::cout << "Update failed.\n";
    }
}

void RoleMenuHandler::deleteStudent() {
    const int id = utils::readInt("Enter student ID to delete: ");
    if (studentManager_.deleteStudent(id)) {
        std::cout << "Student deleted.\n";
    } else {
        std::cout << "Student not found.\n";
    }
}

void RoleMenuHandler::viewStudentsByClassSection() const {
    const auto className = utils::readLine("Enter class: ");
    const auto section = utils::readLine("Enter section: ");

    const auto students = studentManager_.getStudentsByClassSection(className, section);
    std::cout << "Found " << students.size() << " student(s).\n";
    for (const auto& student : students) {
        displayStudentProfile(student);
    }
}

void RoleMenuHandler::addPerformance() {
    const int id = utils::readInt("Enter student ID: ");
    const auto subject = utils::readLine("Subject: ");
    const int marks = utils::readInt("Marks: ");
    const auto remarks = utils::readLine("Remarks: ");

    if (studentManager_.addPerformance(id, PerformanceRecord{subject, marks, remarks})) {
        std::cout << "Performance added.\n";
    } else {
        std::cout << "Student not found.\n";
    }
}

void RoleMenuHandler::displayStudentProfile(const Student& student) const {
    std::cout << "\n--- Student Profile ---\n";
    std::cout << "ID: " << student.getId() << '\n';
    std::cout << "Name: " << student.getFullName() << '\n';
    std::cout << "Class: " << student.getStudentClass() << '\n';
    std::cout << "Section: " << student.getSection() << '\n';
    std::cout << "DOB: " << student.getDob() << '\n';
    std::cout << "Gender: " << genderToString(student.getGender()) << '\n';
    std::cout << "Address: " << student.getAddress() << '\n';
    std::cout << "Parent Name: " << student.getParentName() << '\n';
    std::cout << "Phone: " << student.getPhoneNumber() << '\n';
    std::cout << "Admission Date: " << student.getAdmissionDate() << '\n';

    std::cout << "Performance:\n";
    if (student.getPerformance().empty()) {
        std::cout << "  No performance records available.\n";
    } else {
        for (const auto& [subject, marks, remarks] : student.getPerformance()) {
            std::cout << "  * " << subject << " -> " << marks << " (" << remarks << ")\n";
        }
    }
}

} // namespace sms
