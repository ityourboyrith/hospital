#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <iostream>
#include <string>
#include <utility>

class Appointment {
private:
    int id;
    int patientId;
    int doctorId;
    std::string date;
    std::string time;

public:
    Appointment(int id = 0, int patientId = 0, int doctorId = 0,
                std::string date = "", std::string time = "")
        : id(id), patientId(patientId), doctorId(doctorId),
          date(std::move(date)), time(std::move(time)) {}

    int getId() const { return id; }
    int getPatientId() const { return patientId; }
    int getDoctorId() const { return doctorId; }
    std::string getDate() const { return date; }
    std::string getTime() const { return time; }

    void reschedule(const std::string& newDate, const std::string& newTime) {
        date = newDate;
        time = newTime;
    }

    void display() const {
        std::cout << "[Appointment #" << id << "] Patient #" << patientId
                  << " with Doctor #" << doctorId
                  << " on " << date << " at " << time << '\n';
    }
};

#endif // APPOINTMENT_H