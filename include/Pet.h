#ifndef PET_H
#define PET_H

#include <string>
using namespace std;

class Pet {
public:
    string petID;
    string ownerID;
    string name;
    string breed;
    string age;
    string medicalHistory;
    string vaccinationStatus;

    Pet();
    Pet(const string& petID, const string& ownerID, const string& name, const string& breed,
        const string& age, const string& medHistory, const string& vaccStatus);

    // userRole: "staff", "vet", or "admin"
    static void addPet(const string& userRole);
    static void viewPets();
    static void updatePet(const string& userRole);
    static void deletePet();
};

#endif // PET_H
