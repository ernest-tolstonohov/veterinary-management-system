#include "Utils.h"
#include <fstream>
#include <cstdio>
#include <cctype>
#include <regex>
#include <ctime>

namespace Utils {

    string generateUniqueID(const string& filename, char prefix) {
        ifstream infile(filename);
        int count = 0;
        std::string line;
        while (getline(infile, line)) {
            if (!line.empty())
                count++;
        }
        infile.close();
        int newID = count + 1;
        char buffer[10];
        sprintf_s(buffer, sizeof(buffer), "%c%04d", prefix, newID);
        return string(buffer);
    }

    bool validateEmail(const string& email) {
        return (email.find('@') != string::npos);
    }

    bool validatePhone(const string& phone) {
        regex phonePattern(R"(\b\d{11}\b)");
        return regex_match(phone, phonePattern);
    }

    bool validateAge(const string& ageStr) {
        if (ageStr.empty())
            return false;
        for (char c : ageStr) {
            if (!isdigit(c))
                return false;
        }
        return true;
    }

    bool validateFullName(const string& fullName) {
        regex namePattern(R"(^[A-Za-z\s]+$)");
        return regex_match(fullName, namePattern);
    }

    bool validateDateFormat(const string& dob) {
        regex datePattern(R"(\b\d{2}-\d{2}-\d{4}\b)");
        return regex_match(dob, datePattern);
    }

    bool validateDate(const string& dob) {
        if (!validateDateFormat(dob)) return false;

        int day, month, year;
        if (sscanf_s(dob.c_str(), "%2d-%2d-%4d", &day, &month, &year) != 3) {
            return false;
        }

        int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
            daysInMonth[1] = 29;
        }

        if (month < 1 || month > 12 || day < 1 || day > daysInMonth[month - 1]) {
            return false;
        }

        return true;
    }

    bool validateTime(const std::string& timeStr) {
        std::regex timePattern(R"(^([01]\d|2[0-3]):([0-5]\d)$)");
        return std::regex_match(timeStr, timePattern);
    }

    bool validateAppointmentStatus(const std::string& status) {
        return (status == "scheduled" || status == "completed" || status == "cancelled");
    }

} 
