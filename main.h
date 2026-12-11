#ifndef MAIN_H
#define MAIN_H

#include "patient.h"
#include "doctor.h"
#include "appointment.h"
#include "payment.h"
#include "medicine.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

constexpr const char* PATIENTS_FILE     = "patients.txt";
constexpr const char* DOCTORS_FILE      = "doctors.txt";
constexpr const char* APPOINTMENTS_FILE = "appointments.txt";
constexpr const char* MEDICINES_FILE    = "medicines.txt";
constexpr const char* PAYMENTS_FILE     = "payments.txt";

inline void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

inline void showMainMenu() {
    std::cout << "\n=== HOSPITAL MANAGEMENT SYSTEM ===\n"
              << "1. Create Patient\n"
              << "2. Read Patients\n"
              << "3. Update Patient Diagnosis\n"
              << "4. Delete Patient\n"
              << "5. View Doctors\n"
              << "6. View Appointments\n"
              << "7. View Medicines\n"
              << "8. View Payments\n"
              << "9. Save Patients to File\n"
              << "0. Save & Exit\n"
              << "Choice: ";
}

#endif // MAIN_H