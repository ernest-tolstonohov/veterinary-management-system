#include "Owner.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdio>
using namespace std;

Owner::Owner() {}

Owner::Owner(const string& id, const string& name, const string& address, const string& phone, const string& email)
    : ownerID(id), name(name), address(address), phone(phone), email(email) {
}

void Owner::addOwner() {
    string filename = "data/owners.txt";
    string name, address, phone, email;

    cout << "Enter owner name: ";
    getline(cin, name);
    while (!Utils::validateFullName(name)) {
        cout << "Invalid name format. Please enter a valid full name (only letters and spaces): ";
        getline(cin, name);
    }

    cout << "Enter address: ";
    getline(cin, address);

    do {
        cout << "Enter phone number: ";
        getline(cin, phone);
        if (!Utils::validatePhone(phone))
            cout << "Invalid phone. Please try again." << endl;
    } while (!Utils::validatePhone(phone));

    do {
        cout << "Enter email: ";
        getline(cin, email);
        if (!Utils::validateEmail(email))
            cout << "Invalid email. Please try again." << endl;
    } while (!Utils::validateEmail(email));

    string ownerID = Utils::generateUniqueID(filename, 'o');

    ofstream outFile(filename, ios::app);
    if (outFile.is_open()) {
        outFile << ownerID << "," << name << "," << address << "," << phone << "," << email << endl;
        outFile.close();
        cout << "Owner added successfully with ID: " << ownerID << endl;
    }
    else {
        cerr << "Error: Unable to open " << filename << " for writing." << endl;
    }
}

void Owner::viewOwners() {
    string filename = "data/owners.txt";
    ifstream inFile(filename);
    if (inFile.is_open()) {
        string line;
        cout << "\n--- Registered Owners ---" << endl;
        cout << "ID,Name,Address,Phone,Email" << endl;
        cout << "-------------------------------------" << endl;
        while (getline(inFile, line)) {
            cout << line << endl;
        }
        inFile.close();
    }
    else {
        cerr << "Error: Unable to open " << filename << " for reading." << endl;
    }
}

void Owner::updateOwner() {
    string filename = "data/owners.txt";
    cout << "Enter Owner ID to update (e.g., o0001): ";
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
            string id, name, address, phone, email;
            getline(iss, id, ',');
            getline(iss, name, ',');
            getline(iss, address, ',');
            getline(iss, phone, ',');
            getline(iss, email);

            cout << "Updating record for Owner ID " << updateID << endl;

            cout << "Current Name: " << name << ". Enter new name (or press Enter to keep): ";
            string newName;
            getline(cin, newName);
            if (!newName.empty()) {
                while (!Utils::validateFullName(newName)) {
                    cout << "Invalid name format. Please enter a valid full name (only letters and spaces): ";
                    getline(cin, newName);
                }
                name = newName;
            }

            cout << "Current Address: " << address << ". Enter new address (or press Enter to keep): ";
            string newAddress;
            getline(cin, newAddress);
            if (!newAddress.empty()) {
                address = newAddress;
            }

            cout << "Current Phone: " << phone << ". Enter new phone (or press Enter to keep): ";
            string newPhone;
            getline(cin, newPhone);
            if (!newPhone.empty()) {
                while (!Utils::validatePhone(newPhone)) {
                    cout << "Invalid phone number. Please enter a valid phone number (11 digits): ";
                    getline(cin, newPhone);
                }
                phone = newPhone;
            }

            cout << "Current Email: " << email << ". Enter new email (or press Enter to keep): ";
            string newEmail;
            getline(cin, newEmail);
            if (!newEmail.empty()) {
                while (!Utils::validateEmail(newEmail)) {
                    cout << "Invalid email format. Please enter a valid email: ";
                    getline(cin, newEmail);
                }
                email = newEmail;
            }

            outFile << id << "," << name << "," << address << "," << phone << "," << email << endl;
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
        cout << "Owner record updated successfully." << endl;
    }
    else {
        remove(tempFilename.c_str());
        cout << "Owner with ID " << updateID << " not found." << endl;
    }
}

void Owner::deleteOwner() {
    string filename = "data/owners.txt";
    cout << "Enter Owner ID to delete: ";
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
        cout << "Owner deleted successfully." << endl;
    }
    else {
        remove(tempFilename.c_str());
        cout << "Owner with ID " << delID << " not found." << endl;
    }
}
