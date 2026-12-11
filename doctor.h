#ifndef DOCTOR_H
#define DOCTOR_H

#include <iostream>
#include <string>
#include <utility>

class Doctor {
private:
    int id;
    std::string name;
    std::string specialty;
    double consultationFee;

public:
    Doctor(int id = 0, std::string name = "", std::string specialty = "General", double consultationFee = 25.0)
        : id(id), name(std::move(name)), specialty(std::move(specialty)), consultationFee(consultationFee) {}

    int getId() const { return id; }
    std::string getName() const { return name; }
    std::string getSpecialty() const { return specialty; }
    double getConsultationFee() const { return consultationFee; }

    void setSpecialty(const std::string& newSpecialty) { specialty = newSpecialty; }
    void setConsultationFee(double newFee) { consultationFee = newFee; }

    void display() const {
        std::cout << "[Doctor #" << id << "] Dr. " << name
                  << " | Specialty: " << specialty
                  << " | Fee: $" << consultationFee << '\n';
    }
};

#endif // DOCTOR_H