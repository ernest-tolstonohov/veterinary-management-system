# Veterinary Management System

> **Note:** This program was developed as a university assignment for managing veterinary clinic data.

## System Diagram

![Class Diagram](app_diagram.png)

## Overview

The Veterinary Management System is a console application written in C++ designed to manage data for a veterinary clinic. The system allows you to store and process records for pet owners, pets, and scheduled appointments. Data is stored in text files, and user input is validated using a variety of functions in the Utils module. The application supports three user roles with different levels of access.

## User Roles and Permissions

There are three user roles, each with its own set of privileges:

### Staff
- **Can perform** create, read, update, and delete operations on pet owner records.
- **Can add and edit** basic pet information (such as name, breed, and age).
- **Does not have access** to edit the pets’ medical information.

### Veterinarian
- **Has access to** all basic information about pets (just like staff).
- **Can add entries** to the pets’ medical history (only append, not edit entirely).
- **Can view** scheduled appointment records and update them if necessary.

### Admin
- **Has full control** over all records: pet owners, pets, and appointments.
- **Can add, update, and delete** all data, including both the basic information and the medical history/vaccination status of pets.

*When the system starts, the user chooses their role, after which the corresponding menu is displayed.*

## Key Classes and Functions

### Owner

**Description:**  
The Owner class is responsible for handling pet owner data. All records are stored in the `owners.txt` file.

**Main Fields:**
- `ownerID` – a unique identifier for the owner (e.g., o0001).
- `name` – the full name of the owner.
- `address` – the address of the owner.
- `phone` – the owner’s phone number.
- `email` – the owner’s email address.

**Main Functions (static methods):**
- `addOwner()` – Prompts the user for owner data, validates it using validation functions, and adds a record to the file.
- `viewOwners()` – Reads and displays all records from the owners file.
- `updateOwner()` – Allows the user to update owner data by entering the `ownerID`. During the update, the input fields are validated (for example, the name is checked with the `validateFullName` function, the phone with `validatePhone`, and the email with `validateEmail`).
- `deleteOwner()` – Deletes an owner record by the specified identifier.

### Pet

**Description:**  
The Pet class manages pet information, which is stored in the `pets.txt` file. When adding a pet, the system verifies that the specified `ownerID` already exists.

**Main Fields:**
- `petID` – a unique identifier for the pet (e.g., p0001).
- `ownerID` – the identifier of the owner (linking to the Owner class).
- `name` – the pet’s name.
- `breed` – the pet’s breed.
- `age` – the pet’s age.
- `medicalHistory` – the pet’s medical history.
- `vaccinationStatus` – the pet’s vaccination status.

**Main Functions (static methods):**
- `addPet(userRole)` – Allows you to add a pet. Before adding, the system checks that the specified `ownerID` exists in the `owners.txt` file. If the role is `"staff"`, only basic fields (name, breed, age) are requested. The roles `"vet"` and `"admin"` can also input medical history and vaccination status.
- `viewPets()` – Displays all records from the pet information file.
- `updatePet(userRole)` – Updates pet information. All users can modify the basic details, veterinarians can add to the medical history, and administrators can fully update the medical fields.
- `deletePet()` – Deletes a pet record by its `petID`.

### Appointment

**Description:**  
The Appointment class is designed for managing appointments. Appointment data is stored in the `appointments.txt` file. During creation, validations ensure that both the `petID` and the `ownerID` exist.

**Main Fields:**
- `appointmentID` – a unique identifier for the appointment (e.g., a0001).
- `petID` – the pet’s identifier for which the appointment is scheduled.
- `ownerID` – the pet owner’s identifier.
- `date` – the date of the appointment (format `DD-MM-YYYY`).
- `time` – the time of the appointment (format `HH:MM` in 24-hour format).
- `status` – the appointment status (allowed values: `scheduled`, `completed`, `cancelled`).

**Main Functions (static methods):**
- `addAppointment()` – Allows you to add a new appointment. The input data (date, time, status) is validated using validation functions.
- `viewAppointments()` – Displays all records of scheduled appointments.
- `updateAppointment()` – Updates the appointment data by the specified `appointmentID`, validating the input data.
- `deleteAppointment()` – Deletes an appointment record by its ID.

### Utils

**Description:**  
The Utils module contains utility (static) functions for:

- **Generating unique identifiers:**  
  The function `generateUniqueID(filename, prefix)` opens the file, counts the number of non-empty lines, and returns a new ID in a format with a prefix (for example, `p0001`, `o0001`, `a0001`).

- **Input validation:**
  - `validateEmail(email)` – Checks that the email contains the `@` symbol.
  - `validatePhone(phone)` – Verifies that the phone number matches the format (11 digits).
  - `validateAge(ageStr)` – Ensures that the age string is not empty and contains only digits.
  - `validateFullName(fullName)` – Checks that the name contains only letters and spaces.
  - `validateDateFormat(dob)` – Verifies that the date matches the `DD-MM-YYYY` format.
  - `validateDate(dob)` – Further checks the validity of the date (ensuring the day and month are valid and, if necessary, that the age is not below 18).
  - `validateTime(time)` – Checks that the time matches the `HH:MM` format in a 24-hour clock.
  - `validateAppointmentStatus(status)` – Verifies that the status is one of the allowed values: `scheduled`, `completed`, or `cancelled`.

## Input Validation

To ensure robustness and data accuracy, the system repeatedly prompts the user until valid input is provided. For example:

- **For Full Names:**  
  The system accepts only letters and spaces; otherwise, the prompt is repeated.

- **For Phone Numbers:**  
  The input must be exactly 11 digits.

- **For Dates:**  
  The expected format is `DD-MM-YYYY`; both the format and the logical correctness (i.e., valid day/month/year) are verified.

- **For Time:**  
  The expected format is `HH:MM` in a 24-hour clock.

- **For Appointment Status:**  
  Only the values `scheduled`, `completed`, or `cancelled` are allowed.

All validation logic is centralized in the Utils module, making it easy to update or extend the checks in the future.
