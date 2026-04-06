#include "FileManager.hpp"

#include <fstream>

namespace sms {

bool FileManager::saveStudents(const std::string& path, const std::vector<Student>& students) {
    std::ofstream output(path, std::ios::trunc);
    if (!output) {
        return false;
    }

    for (const auto& student : students) {
        output << student.toStorageString() << '\n';
    }
    return true;
}

std::vector<Student> FileManager::loadStudents(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
        return {};
    }

    std::vector<Student> students;
    std::string line;
    while (std::getline(input, line)) {
        if (const auto student = Student::fromStorageString(line); student.has_value()) {
            students.push_back(*student);
        }
    }
    return students;
}

bool FileManager::appendRequestLog(const std::string& path, const std::string& message) {
    std::ofstream output(path, std::ios::app);
    if (!output) {
        return false;
    }

    output << message << '\n';
    return true;
}

} // namespace sms
