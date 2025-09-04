#include <iostream>
#include "Owner.h"
#include "Pet.h"
#include "Appointment.h"
#include "Utils.h"
using namespace std;

void menuStaff() {
    int choice;
    do {
        cout << "\n--- STAFF MENU ---" << endl;
        cout << "1. Add Owner" << endl;
        cout << "2. View Owners" << endl;
        cout << "3. Update Owner" << endl;
        cout << "4. Delete Owner" << endl;
        cout << "5. Add Pet (basic info only)" << endl;
        cout << "6. View Pets" << endl;
        cout << "7. Update Pet (basic info)" << endl;
        cout << "8. Delete Pet" << endl;
        cout << "9. Add Appointment" << endl;
        cout << "10. View Appointments" << endl;
        cout << "11. Update Appointment" << endl;
        cout << "12. Delete Appointment" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            choice = -1;
            cin.clear();
            cin.ignore();
            cout << "Invalid input, please enter a number." << endl;
            continue;
        }
        cin.ignore(); 
        switch (choice) {
        case 1: Owner::addOwner(); break;
        case 2: Owner::viewOwners(); break;
        case 3: Owner::updateOwner(); break;
        case 4: Owner::deleteOwner(); break;
        case 5: Pet::addPet("staff"); break;
        case 6: Pet::viewPets(); break;
        case 7: Pet::updatePet("staff"); break;
        case 8: Pet::deletePet(); break;
        case 9: Appointment::addAppointment(); break;
        case 10: Appointment::viewAppointments(); break;
        case 11: Appointment::updateAppointment(); break;
        case 12: Appointment::deleteAppointment(); break;
        case 0: cout << "Exiting Staff Menu." << endl; break;
        default: cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 0);
}

void menuVet() {
    int choice;
    do {
        cout << "\n--- VETERINARIAN MENU ---" << endl;
        cout << "1. View Pets" << endl;
        cout << "2. Update Pet (add to medical history)" << endl;
        cout << "3. View Appointments" << endl;
        cout << "4. Update Appointment" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            choice = -1;
            cin.clear();
            cin.ignore();
            cout << "Invalid input, please enter a number." << endl;
            continue;
        }
        cin.ignore();
        switch (choice) {
        case 1: Pet::viewPets(); break;
        case 2: Pet::updatePet("vet"); break;
        case 3: Appointment::viewAppointments(); break;
        case 4: Appointment::updateAppointment(); break;
        case 0: cout << "Exiting Vet Menu." << endl; break;
        default: cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 0);
}

void menuAdmin() {
    int choice;
    do {
        cout << "\n--- ADMIN MENU ---" << endl;
        cout << "1. Add Owner" << endl;
        cout << "2. View Owners" << endl;
        cout << "3. Update Owner" << endl;
        cout << "4. Delete Owner" << endl;
        cout << "5. Add Pet" << endl;
        cout << "6. View Pets" << endl;
        cout << "7. Update Pet (all fields)" << endl;
        cout << "8. Delete Pet" << endl;
        cout << "9. Add Appointment" << endl;
        cout << "10. View Appointments" << endl;
        cout << "11. Update Appointment" << endl;
        cout << "12. Delete Appointment" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            choice = -1;
            cin.clear();
            cin.ignore();
            cout << "Invalid input, please enter a number." << endl;
            continue;
        }
        cin.ignore();
        switch (choice) {
        case 1: Owner::addOwner(); break;
        case 2: Owner::viewOwners(); break;
        case 3: Owner::updateOwner(); break;
        case 4: Owner::deleteOwner(); break;
        case 5: Pet::addPet("admin"); break;
        case 6: Pet::viewPets(); break;
        case 7: Pet::updatePet("admin"); break;
        case 8: Pet::deletePet(); break;
        case 9: Appointment::addAppointment(); break;
        case 10: Appointment::viewAppointments(); break;
        case 11: Appointment::updateAppointment(); break;
        case 12: Appointment::deleteAppointment(); break;
        case 0: cout << "Exiting Admin Menu." << endl; break;
        default: cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 0);
}

int main() {
    int roleChoice;
    string role;
    cout << "Welcome to the Veterinary Management System" << endl;
    do {
        cout << "Select your role:" << endl;
        cout << "1. Staff" << endl;
        cout << "2. Veterinarian" << endl;
        cout << "3. Admins" << endl;
        cout << "Enter choice (1-3): ";
        if (!(cin >> roleChoice)) {
            roleChoice = -1;
            cin.clear();
            cin.ignore();
            cout << "Invalid input, please enter a number." << endl;
            continue;
        }
        cin.ignore();
        switch (roleChoice) {
        case 1:
            role = "staff";
            menuStaff();
            break;
        case 2:
            role = "vet";
            menuVet();
            break;
        case 3:
            role = "admin";
            menuAdmin();
            break;
        default:
            cout << "Invalid role selected." << endl;
        }
    } while (roleChoice != 0);

    cout << "Thank you for using the system." << endl;
    return 0;
}
