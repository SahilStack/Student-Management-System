#ifndef FILE_MANAGER_HPP
#define FILE_MANAGER_HPP

#include "Student.hpp"

#include <string>
#include <vector>

namespace sms {

class FileManager {
public:
    static bool saveStudents(const std::string& path, const std::vector<Student>& students);
    static std::vector<Student> loadStudents(const std::string& path);
    static bool appendRequestLog(const std::string& path, const std::string& message);
};

} // namespace sms

#endif
