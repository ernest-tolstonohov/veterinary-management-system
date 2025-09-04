#include "Pet.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdio>
using namespace std;

Pet::Pet() {}

Pet::Pet(const string& petID, const string& ownerID, const string& name, const string& breed,
    const string& age, const string& medHistory, const string& vaccStatus)
    : petID(petID), ownerID(ownerID), name(name), breed(breed), age(age),
    medicalHistory(medHistory), vaccinationStatus(vaccStatus) {
}

void Pet::addPet(const string& userRole) {
    string filename = "data/pets.txt";
    cout << "Adding new pet..." << endl;

    cout << "Enter existing Owner ID (e.g., o0001): ";
    string ownerID;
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
            cout << "Error: Owner ID " << ownerID << " does not exist. Cannot add pet." << endl;
            return;
        }
    }

    string name, breed, age;
    string medHistory = "", vaccStatus = "";

    cout << "Enter pet name: ";
    getline(cin, name);
    while (!Utils::validateFullName(name)) {
        cout << "Invalid pet name. Please enter a valid pet name (only letters and spaces): ";
        getline(cin, name);
    }

    cout << "Enter pet breed: ";
    getline(cin, breed);
    while (!Utils::validateFullName(breed)) {
        cout << "Invalid pet breed. Please enter a valid breed (only letters and spaces): ";
        getline(cin, breed);
    }


    do {
        cout << "Enter pet age: ";
        getline(cin, age);
        if (!Utils::validateAge(age))
            cout << "Invalid age. Please enter numeric value." << endl;
    } while (!Utils::validateAge(age));

    if (userRole == "admin" || userRole == "vet") {
        cout << "Enter medical history: ";
        getline(cin, medHistory);
        cout << "Enter vaccination status (Y/N): ";
        getline(cin, vaccStatus);
    }

    string petID = Utils::generateUniqueID(filename, 'p');
    ofstream outFile(filename, ios::app);
    if (outFile.is_open()) {
        outFile << petID << "," << ownerID << "," << name << "," << breed << "," << age << "," << medHistory << "," << vaccStatus << endl;
        outFile.close();
        cout << "Pet added successfully with ID: " << petID << endl;
    }
    else {
        cerr << "Error: Unable to open " << filename << " for writing." << endl;
    }
}

void Pet::viewPets() {
    string filename = "data/pets.txt";
    ifstream inFile(filename);
    if (inFile.is_open()) {
        string line;
        cout << "\n--- Pet Records ---" << endl;
        cout << "ID,OwnerID,Name,Breed,Age,MedicalHistory,VaccinationStatus" << endl;
        cout << "-----------------------------------------------------------" << endl;
        while (getline(inFile, line)) {
            cout << line << endl;
        }
        inFile.close();
    }
    else {
        cerr << "Error: Unable to open " << filename << " for reading." << endl;
    }
}

void Pet::updatePet(const string& userRole) {
    string filename = "data/pets.txt";
    cout << "Enter Pet ID to update (e.g., p0001): ";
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
            string pet_id, owner_id, name, breed, age, medHistory, vaccStatus;
            getline(iss, pet_id, ',');
            getline(iss, owner_id, ',');
            getline(iss, name, ',');
            getline(iss, breed, ',');
            getline(iss, age, ',');
            getline(iss, medHistory, ',');
            getline(iss, vaccStatus);

            cout << "Updating record for Pet ID " << updateID << endl;
            cout << "Current Name: " << name << ". Enter new name (or press Enter to keep): ";
            string newName;
            getline(cin, newName);
            if (!newName.empty()) {
                while (!Utils::validateFullName(newName)) {
                    cout << "Invalid pet name. Please enter a valid pet name (only letters and spaces): ";
                    getline(cin, newName);
                }
                name = newName;
            }

            cout << "Current Breed: " << breed << ". Enter new breed (or press Enter to keep): ";
            string newBreed;
            getline(cin, newBreed);
            if (!newBreed.empty()) {
                while (!Utils::validateFullName(newBreed)) {
                    cout << "Invalid pet breed. Please enter a valid pet breed (only letters and spaces): ";
                    getline(cin, newBreed);
                }
                breed = newBreed;
            }

            cout << "Current Age: " << age << ". Enter new age (or press Enter to keep): ";
            string newAge;
            getline(cin, newAge);
            if (!newAge.empty()) {
                while (!Utils::validateAge(newAge)) {
                    cout << "Invalid age. Enter numeric value: ";
                    getline(cin, newAge);
                }
                age = newAge;
            }

            if (userRole == "admin" || userRole == "vet") {
                cout << "Current Medical History: " << medHistory << ". Enter new value (or press Enter to keep): ";
                string newMed;
                getline(cin, newMed);
                if (!newMed.empty()) medHistory = newMed;

                cout << "Current Vaccination Status: " << vaccStatus << ". Enter new value (or press Enter to keep): ";
                string newVacc;
                getline(cin, newVacc);
                if (!newVacc.empty()) vaccStatus = newVacc;
            }

            outFile << pet_id << "," << owner_id << "," << name << "," << breed << "," << age << "," << medHistory << "," << vaccStatus << endl;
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
        cout << "Pet record updated successfully." << endl;
    }
    else {
        remove(tempFilename.c_str());
        cout << "Pet with ID " << updateID << " not found." << endl;
    }
}

void Pet::deletePet() {
    string filename = "data/pets.txt";
    cout << "Enter Pet ID to delete: ";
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
        cout << "Pet deleted successfully." << endl;
    }
    else {
        remove(tempFilename.c_str());
        cout << "Pet with ID " << delID << " not found." << endl;
    }
}
