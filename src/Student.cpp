#include "Student.hpp"
#include "Utils.hpp"

#include <sstream>
#include <utility>

namespace sms {

namespace {
constexpr char kFieldDelimiter = '|';
constexpr char kRecordDelimiter = ';';
constexpr char kPerformanceDelimiter = ',';

std::string escape(std::string value) {
    for (char& c : value) {
        if (c == kFieldDelimiter || c == kRecordDelimiter || c == kPerformanceDelimiter) {
            c = '/';
        }
    }
    return value;
}
} // namespace

Student::Student(int id,
                 std::string fullName,
                 std::string studentClass,
                 std::string section,
                 std::string dob,
                 Gender gender,
                 std::string address,
                 std::string parentName,
                 std::string phoneNumber,
                 std::string admissionDate)
    : id_(id),
      fullName_(std::move(fullName)),
      class_(std::move(studentClass)),
      section_(std::move(section)),
      dob_(std::move(dob)),
      gender_(gender),
      address_(std::move(address)),
      parentName_(std::move(parentName)),
      phoneNumber_(std::move(phoneNumber)),
      admissionDate_(std::move(admissionDate)) {}

int Student::getId() const { return id_; }
const std::string& Student::getFullName() const { return fullName_; }
const std::string& Student::getStudentClass() const { return class_; }
const std::string& Student::getSection() const { return section_; }
const std::string& Student::getDob() const { return dob_; }
Gender Student::getGender() const { return gender_; }
const std::string& Student::getAddress() const { return address_; }
const std::string& Student::getParentName() const { return parentName_; }
const std::string& Student::getPhoneNumber() const { return phoneNumber_; }
const std::string& Student::getAdmissionDate() const { return admissionDate_; }
const std::vector<PerformanceRecord>& Student::getPerformance() const { return performance_; }

void Student::setFullName(const std::string& fullName) { fullName_ = fullName; }
void Student::setStudentClass(const std::string& studentClass) { class_ = studentClass; }
void Student::setSection(const std::string& section) { section_ = section; }
void Student::setDob(const std::string& dob) { dob_ = dob; }
void Student::setGender(Gender gender) { gender_ = gender; }
void Student::setAddress(const std::string& address) { address_ = address; }
void Student::setParentName(const std::string& parentName) { parentName_ = parentName; }
void Student::setPhoneNumber(const std::string& phoneNumber) { phoneNumber_ = phoneNumber; }
void Student::setAdmissionDate(const std::string& admissionDate) { admissionDate_ = admissionDate; }

void Student::addPerformanceRecord(const PerformanceRecord& record) { performance_.push_back(record); }

std::string Student::toStorageString() const {
    std::vector<std::string> fields = {
        std::to_string(id_),
        escape(fullName_),
        escape(class_),
        escape(section_),
        escape(dob_),
        genderToString(gender_),
        escape(address_),
        escape(parentName_),
        escape(phoneNumber_),
        escape(admissionDate_)};

    std::vector<std::string> performanceParts;
    for (const auto& [subject, marks, remarks] : performance_) {
        performanceParts.emplace_back(escape(subject) + kPerformanceDelimiter + std::to_string(marks) + kPerformanceDelimiter + escape(remarks));
    }
    fields.push_back(utils::join(performanceParts, kRecordDelimiter));
    return utils::join(fields, kFieldDelimiter);
}

std::optional<Student> Student::fromStorageString(const std::string& line) {
    const auto fields = utils::split(line, kFieldDelimiter);
    if (fields.size() < 11) {
        return std::nullopt;
    }

    Student student(std::stoi(fields[0]),
                    fields[1],
                    fields[2],
                    fields[3],
                    fields[4],
                    stringToGender(fields[5]),
                    fields[6],
                    fields[7],
                    fields[8],
                    fields[9]);

    if (!fields[10].empty()) {
        const auto entries = utils::split(fields[10], kRecordDelimiter);
        for (const auto& entry : entries) {
            const auto parts = utils::split(entry, kPerformanceDelimiter);
            if (parts.size() == 3) {
                student.addPerformanceRecord(PerformanceRecord{parts[0], std::stoi(parts[1]), parts[2]});
            }
        }
    }
    return student;
}

std::string genderToString(const Gender gender) {
    switch (gender) {
        case Gender::Male:
            return "Male";
        case Gender::Female:
            return "Female";
        case Gender::Other:
            return "Other";
        case Gender::Unspecified:
        default:
            return "Unspecified";
    }
}

Gender stringToGender(const std::string& value) {
    const auto normalized = utils::toLower(value);
    if (normalized == "male") {
        return Gender::Male;
    }
    if (normalized == "female") {
        return Gender::Female;
    }
    if (normalized == "other") {
        return Gender::Other;
    }
    return Gender::Unspecified;
}

} // namespace sms
