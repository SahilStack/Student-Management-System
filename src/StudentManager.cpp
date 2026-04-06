#include "StudentManager.hpp"
#include "FileManager.hpp"
#include "Utils.hpp"

#include <algorithm>

namespace sms {

StudentManager::StudentManager(std::string storagePath)
    : storagePath_(std::move(storagePath)) {}

void StudentManager::load() {
    students_ = FileManager::loadStudents(storagePath_);
}

bool StudentManager::save() const {
    return FileManager::saveStudents(storagePath_, students_);
}

Student StudentManager::addStudent(const std::string& fullName,
                                   const std::string& studentClass,
                                   const std::string& section,
                                   const std::string& dob,
                                   const Gender gender,
                                   const std::string& address,
                                   const std::string& parentName,
                                   const std::string& phoneNumber,
                                   const std::string& admissionDate) {
    Student student(nextId(), fullName, studentClass, section, dob, gender, address, parentName, phoneNumber, admissionDate);
    students_.push_back(student);
    return student;
}

bool StudentManager::updateStudent(const int id, const Student& replacement) {
    for (auto& student : students_) {
        if (student.getId() == id) {
            student = replacement;
            return true;
        }
    }
    return false;
}

bool StudentManager::deleteStudent(const int id) {
    const auto before = students_.size();
    std::erase_if(students_, [id](const Student& student) { return student.getId() == id; });
    return students_.size() != before;
}

std::optional<Student> StudentManager::getStudentById(const int id) const {
    for (const auto& student : students_) {
        if (student.getId() == id) {
            return student;
        }
    }
    return std::nullopt;
}

std::vector<Student> StudentManager::getStudentsByClassSection(const std::string& studentClass,
                                                               const std::string& section) const {
    std::vector<Student> filtered;
    for (const auto& student : students_) {
        if (utils::toLower(student.getStudentClass()) == utils::toLower(studentClass) &&
            utils::toLower(student.getSection()) == utils::toLower(section)) {
            filtered.push_back(student);
        }
    }
    return filtered;
}

std::vector<Student> StudentManager::searchByName(const std::string& query) const {
    std::vector<Student> result;
    const auto normalized = utils::toLower(query);

    for (const auto& student : students_) {
        if (utils::toLower(student.getFullName()).find(normalized) != std::string::npos) {
            result.push_back(student);
        }
    }
    return result;
}

const std::vector<Student>& StudentManager::getAllStudents() const {
    return students_;
}

bool StudentManager::addPerformance(const int studentId, const PerformanceRecord& record) {
    for (auto& student : students_) {
        if (student.getId() == studentId) {
            student.addPerformanceRecord(record);
            return true;
        }
    }
    return false;
}

int StudentManager::nextId() const {
    int maxId = 0;
    for (const auto& student : students_) {
        maxId = std::max(maxId, student.getId());
    }
    return maxId + 1;
}

} // namespace sms
