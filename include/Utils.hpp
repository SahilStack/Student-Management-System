#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <vector>

namespace sms::utils {

std::string trim(const std::string& value);
std::string toLower(std::string value);
std::vector<std::string> split(const std::string& text, char delimiter);
std::string join(const std::vector<std::string>& values, char delimiter);
std::string currentTimestamp();

int readInt(const std::string& prompt);
std::string readLine(const std::string& prompt);
void printHeader(const std::string& title);

} // namespace sms::utils

#endif
