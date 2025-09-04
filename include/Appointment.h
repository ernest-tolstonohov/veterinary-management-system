#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <string>
using namespace std;

class Appointment {
public:
    string appointmentID;
    string petID;
    string ownerID;
    string date;
    string time;
    string status;

    Appointment();
    Appointment(const string& id, const string& petID, const string& ownerID,
        const string& date, const string& time, const string& status);

    static void addAppointment();
    static void viewAppointments();
    static void updateAppointment();
    static void deleteAppointment();
};

#endif // APPOINTMENT_H
