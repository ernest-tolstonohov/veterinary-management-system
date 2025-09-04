#ifndef UTILS_H
#define UTILS_H

#include <string>
using namespace std;

namespace Utils {

	string generateUniqueID(const string& filename, char prefix);

	bool validateEmail(const string& email);

	bool validatePhone(const string& phone);

	bool validateAge(const string& ageStr);

    bool validateFullName(const std::string& fullName);

    bool validateDateFormat(const std::string& dob);

    bool validateDate(const std::string& dob);

	bool validateTime(const std::string& time);
	bool validateAppointmentStatus(const std::string& status);

}
#endif // UTILS_H
