#ifndef STUDENT_MANAGER_HPP
#define STUDENT_MANAGER_HPP

#include "Student.hpp"

#include <optional>
#include <string>
#include <vector>

namespace sms {

class StudentManager {
public:
    explicit StudentManager(std::string storagePath);

    void load();
    bool save() const;

    Student addStudent(const std::string& fullName,
                       const std::string& studentClass,
                       const std::string& section,
                       const std::string& dob,
                       Gender gender,
                       const std::string& address,
                       const std::string& parentName,
                       const std::string& phoneNumber,
                       const std::string& admissionDate);

    bool updateStudent(int id, const Student& replacement);
    bool deleteStudent(int id);

    [[nodiscard]] std::optional<Student> getStudentById(int id) const;
    [[nodiscard]] std::vector<Student> getStudentsByClassSection(const std::string& studentClass,
                                                                 const std::string& section) const;
    [[nodiscard]] std::vector<Student> searchByName(const std::string& query) const;
    [[nodiscard]] const std::vector<Student>& getAllStudents() const;

    bool addPerformance(int studentId, const PerformanceRecord& record);

private:
    [[nodiscard]] int nextId() const;

    std::string storagePath_;
    std::vector<Student> students_;
};

} // namespace sms

#endif
