#include "Appointment.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdio>
using namespace std;

Appointment::Appointment() {}

Appointment::Appointment(const string& id, const string& petID, const string& ownerID,
    const string& date, const string& time, const string& status)
    : appointmentID(id), petID(petID), ownerID(ownerID), date(date), time(time), status(status) {
}

void Appointment::addAppointment() {
    string filename = "data/appointments.txt";
    cout << "Adding new appointment..." << endl;
    string petID, ownerID, date, time, status;

    cout << "Enter Pet ID (e.g., p0001): ";
    getline(cin, petID);
    {
        ifstream petFile("pets.txt");
        bool petExists = false;
        string line;
        while (getline(petFile, line)) {
            if (line.substr(0, 5) == petID) { petExists = true; break; }
        }
        petFile.close();
        if (!petExists) {
            cout << "Error: Pet ID " << petID << " does not exist. Cannot add appointment." << endl;
            return;
        }
    }

    cout << "Enter Owner ID (e.g., o0001): ";
    getline(cin, ownerID);
    {
        ifstream ownerFile("owners.txt");
        bool ownerExists = false;
        string line;
        while (getline(ownerFile, line)) {
            if (line.substr(0, 5) == ownerID) { ownerExists = true; break; }
        }
        ownerFile.close();
        if (!ownerExists) {
            cout << "Error: Owner ID " << ownerID << " does not exist. Cannot add appointment." << endl;
            return;
        }
    }

    do {
        cout << "Enter appointment date (DD-MM-YYYY): ";
        getline(cin, date);
        if (!Utils::validateDate(date)) {
            cout << "Invalid date format. Please enter date as DD-MM-YYYY." << endl;
        }
    } while (!Utils::validateDate(date));

    do {
        cout << "Enter appointment time (HH:MM): ";
        getline(cin, time);
        if (!Utils::validateTime(time)) {
            cout << "Invalid time format. Please enter time as HH:MM (24-hour format)." << endl;
        }
    } while (!Utils::validateTime(time));

    do {
        cout << "Enter status (scheduled/completed/cancelled): ";
        getline(cin, status);
        if (!Utils::validateAppointmentStatus(status)) {
            cout << "Invalid status. Allowed values: scheduled, completed, cancelled." << endl;
        }
    } while (!Utils::validateAppointmentStatus(status));

    string appID = Utils::generateUniqueID(filename, 'a');
    ofstream outFile(filename, ios::app);
    if (outFile.is_open()) {
        outFile << appID << "," << petID << "," << ownerID << "," << date << "," << time << "," << status << endl;
        outFile.close();
        cout << "Appointment added successfully with ID: " << appID << endl;
    }
    else {
        cerr << "Error: Unable to open " << filename << " for writing." << endl;
    }
}

void Appointment::viewAppointments() {
    string filename = "data/appointments.txt";
    ifstream inFile(filename);
    if (inFile.is_open()) {
        string line;
        cout << "\n--- Appointments ---" << endl;
        cout << "ID,PetID,OwnerID,Date,Time,Status" << endl;
        cout << "----------------------------------------" << endl;
        while (getline(inFile, line)) {
            cout << line << endl;
        }
        inFile.close();
    }
    else {
        cerr << "Error: Unable to open " << filename << " for reading." << endl;
    }
}

void Appointment::updateAppointment() {
    string filename = "data/appointments.txt";
    cout << "Enter Appointment ID to update (e.g., a0001): ";
    string updateID;
    getline(cin, updateID);

    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cerr << "Error: Unable to open " << filename << " for reading." << endl;
        return;
    }

    string tempFilename = "temp.txt";
    ofstream outFile(tempFilename);
    bool found = false;
    string line;

    while (getline(inFile, line)) {
        if (line.substr(0, 5) == updateID) {
            found = true;
            istringstream iss(line);
            string appID, petID, ownerID, date, time, status;
            getline(iss, appID, ',');
            getline(iss, petID, ',');
            getline(iss, ownerID, ',');
            getline(iss, date, ',');
            getline(iss, time, ',');
            getline(iss, status);

            cout << "Updating appointment " << updateID << endl;
            cout << "Current date: " << date << ". Enter new date (or press Enter to keep): ";
            string newDate;
            getline(cin, newDate);
            if (!newDate.empty()) {
                while (!Utils::validateDate(newDate)) {
                    cout << "Invalid date format. Please enter date as DD-MM-YYYY: ";
                    getline(cin, newDate);
                }
                date = newDate;
            }

            cout << "Current time: " << time << ". Enter new time (or press Enter to keep): ";
            string newTime;
            getline(cin, newTime);
            if (!newTime.empty()) {
                while (!Utils::validateTime(newTime)) {
                    cout << "Invalid time format. Please enter time as HH:MM (24-hour format): ";
                    getline(cin, newTime);
                }
                time = newTime;
            }

            cout << "Current status: " << status << ". Enter new status (or press Enter to keep): ";
            string newStatus;
            getline(cin, newStatus);
            if (!newStatus.empty()) {
                while (!Utils::validateAppointmentStatus(newStatus)) {
                    cout << "Invalid status. Allowed values: scheduled, completed, cancelled. Enter new status: ";
                    getline(cin, newStatus);
                }
                status = newStatus;
            }
            outFile << appID << "," << petID << "," << ownerID << "," << date << "," << time << "," << status << endl;
        }
        else {
            outFile << line << endl;
        }
    }

    inFile.close();
    outFile.close();

    if (found) {
        remove(filename.c_str());
        rename(tempFilename.c_str(), filename.c_str());
        cout << "Appointment updated successfully." << endl;
    }
    else {
        remove(tempFilename.c_str());
        cout << "Appointment with ID " << updateID << " not found." << endl;
    }
}

void Appointment::deleteAppointment() {
    string filename = "data/appointments.txt";
    cout << "Enter Appointment ID to delete: ";
    string delID;
    getline(cin, delID);

    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cerr << "Error: Unable to open " << filename << " for reading." << endl;
        return;
    }

    string tempFilename = "temp.txt";
    ofstream outFile(tempFilename);
    bool found = false;
    string line;

    while (getline(inFile, line)) {
        if (line.substr(0, 5) == delID) {
            found = true;
            continue;
        }
        else {
            outFile << line << endl;
        }
    }

    inFile.close();
    outFile.close();

    if (found) {
        remove(filename.c_str());
        rename(tempFilename.c_str(), filename.c_str());
        cout << "Appointment deleted successfully." << endl;
    }
    else {
        remove(tempFilename.c_str());
        cout << "Appointment with ID " << delID << " not found." << endl;
    }
}
