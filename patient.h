#ifndef PATIENT_H
#define PATIENT_H

#include <iostream>
#include <string>
#include <utility>

class Patient {
private:
    int id;
    std::string name;
    int age;
    std::string diagnosis;

public:
    Patient(int id = 0, std::string name = "", int age = 0, std::string diagnosis = "General Checkup")
        : id(id), name(std::move(name)), age(age), diagnosis(std::move(diagnosis)) {}

    int getId() const { return id; }
    std::string getName() const { return name; }
    int getAge() const { return age; }
    std::string getDiagnosis() const { return diagnosis; }

    void setName(const std::string& newName) { name = newName; }
    void setAge(int newAge) { age = newAge; }
    void setDiagnosis(const std::string& newDiagnosis) { diagnosis = newDiagnosis; }

    void display() const {
        std::cout << "[Patient #" << id << "] " << name
                  << " | Age: " << age
                  << " | Diagnosis: " << diagnosis << '\n';
    }
};

#endif // PATIENT_H