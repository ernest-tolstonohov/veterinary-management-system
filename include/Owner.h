#ifndef OWNER_H
#define OWNER_H

#include <string>
using namespace std;

class Owner {
public:
    string ownerID;
    string name;
    string address;
    string phone;
    string email;

    Owner();
    Owner(const string& id, const string& name, const string& address, const string& phone, const string& email);

    static void addOwner();
    static void viewOwners();
    static void updateOwner();
    static void deleteOwner();
};

#endif // OWNER_H
