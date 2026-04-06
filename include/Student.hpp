#ifndef STUDENT_HPP
#define STUDENT_HPP

#include <optional>
#include <string>
#include <vector>

namespace sms {

enum class Gender {
    Male,
    Female,
    Other,
    Unspecified
};

struct PerformanceRecord {
    std::string subject;
    int marks{0};
    std::string remarks;
};

class Student {
public:
    Student() = default;

    Student(int id,
            std::string fullName,
            std::string studentClass,
            std::string section,
            std::string dob,
            Gender gender,
            std::string address,
            std::string parentName,
            std::string phoneNumber,
            std::string admissionDate);

    [[nodiscard]] int getId() const;
    [[nodiscard]] const std::string& getFullName() const;
    [[nodiscard]] const std::string& getStudentClass() const;
    [[nodiscard]] const std::string& getSection() const;
    [[nodiscard]] const std::string& getDob() const;
    [[nodiscard]] Gender getGender() const;
    [[nodiscard]] const std::string& getAddress() const;
    [[nodiscard]] const std::string& getParentName() const;
    [[nodiscard]] const std::string& getPhoneNumber() const;
    [[nodiscard]] const std::string& getAdmissionDate() const;
    [[nodiscard]] const std::vector<PerformanceRecord>& getPerformance() const;

    void setFullName(const std::string& fullName);
    void setStudentClass(const std::string& studentClass);
    void setSection(const std::string& section);
    void setDob(const std::string& dob);
    void setGender(Gender gender);
    void setAddress(const std::string& address);
    void setParentName(const std::string& parentName);
    void setPhoneNumber(const std::string& phoneNumber);
    void setAdmissionDate(const std::string& admissionDate);

    void addPerformanceRecord(const PerformanceRecord& record);

    [[nodiscard]] std::string toStorageString() const;
    static std::optional<Student> fromStorageString(const std::string& line);

private:
    int id_{0};
    std::string fullName_;
    std::string class_;
    std::string section_;
    std::string dob_;
    Gender gender_{Gender::Unspecified};
    std::string address_;
    std::string parentName_;
    std::string phoneNumber_;
    std::string admissionDate_;
    std::vector<PerformanceRecord> performance_;
};

[[nodiscard]] std::string genderToString(Gender gender);
[[nodiscard]] Gender stringToGender(const std::string& value);

} // namespace sms

#endif
