#include "main.h"

void savePatients(const std::vector<Patient> &patients)
{
    std::ofstream out(PATIENTS_FILE);
    for (const auto &p : patients)
    {
        out << p.getId() << '|' << p.getName() << '|'
            << p.getAge() << '|' << p.getDiagnosis() << '\n';
    }
}

void loadPatients(std::vector<Patient> &patients)
{
    patients.clear();
    std::ifstream in(PATIENTS_FILE);
    std::string line;
    while (std::getline(in, line))
    {
        if (line.empty())
            continue;
        std::stringstream ss(line);
        std::string idStr, name, ageStr, diagnosis;
        if (std::getline(ss, idStr, '|') &&
            std::getline(ss, name, '|') &&
            std::getline(ss, ageStr, '|') &&
            std::getline(ss, diagnosis))
        {
            patients.emplace_back(std::stoi(idStr), name, std::stoi(ageStr), diagnosis);
        }
    }
}

void createPatient(std::vector<Patient> &patients, int &nextId)
{
    std::string name, diagnosis;
    int age = 0;

    std::cout << "Patient Name: ";
    std::getline(std::cin, name);
    std::cout << "Age: ";
    if (!(std::cin >> age))
    {
        std::cout << "Invalid age.\n";
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    std::cout << "Diagnosis: ";
    std::getline(std::cin, diagnosis);

    patients.emplace_back(nextId++, name, age, diagnosis);
    savePatients(patients);
    std::cout << "Patient added.\n";
}

void readPatients(const std::vector<Patient> &patients)
{
    if (patients.empty())
    {
        std::cout << "No patients found.\n";
        return;
    }
    for (const auto &p : patients)
    {
        p.display();
    }
}

void updatePatient(std::vector<Patient> &patients)
{
    int id = 0;
    std::cout << "Patient ID to update: ";
    if (!(std::cin >> id))
    {
        std::cout << "Invalid ID.\n";
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    for (auto &p : patients)
    {
        if (p.getId() == id)
        {
            std::string newDiagnosis;
            std::cout << "Current diagnosis: " << p.getDiagnosis() << "\nNew diagnosis: ";
            std::getline(std::cin, newDiagnosis);
            p.setDiagnosis(newDiagnosis);
            savePatients(patients);
            std::cout << "Patient updated.\n";
            return;
        }
    }
    std::cout << "Patient #" << id << " not found.\n";
}

void deletePatient(std::vector<Patient> &patients)
{
    int id = 0;
    std::cout << "Patient ID to delete: ";
    if (!(std::cin >> id))
    {
        std::cout << "Invalid ID.\n";
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    for (auto it = patients.begin(); it != patients.end(); ++it)
    {
        if (it->getId() == id)
        {
            patients.erase(it);
            savePatients(patients);
            std::cout << "Patient #" << id << " deleted.\n";
            return;
        }
    }
    std::cout << "Patient #" << id << " not found.\n";
}
void savePayments(const std::vector<Payment> &payments)
{
    std::ofstream out(PAYMENTS_FILE);
    for (const auto &pay : payments)
    {
        out << pay.getId() << '|' << pay.getPatientId() << '|'
            << pay.getAmount() << '|' << pay.getMethod() << '|'
            << (pay.isPaid() ? 1 : 0) << '\n';
    }
}

void loadPayments(std::vector<Payment> &payments)
{
    payments.clear();
    std::ifstream in(PAYMENTS_FILE);
    std::string line;
    while (std::getline(in, line))
    {
        if (line.empty())
            continue;
        std::stringstream ss(line);
        std::string idStr, patIdStr, amtStr, method, paidStr;
        if (std::getline(ss, idStr, '|') &&
            std::getline(ss, patIdStr, '|') &&
            std::getline(ss, amtStr, '|') &&
            std::getline(ss, method, '|') &&
            std::getline(ss, paidStr))
        {
            payments.emplace_back(std::stoi(idStr), std::stoi(patIdStr),
                                  std::stod(amtStr), method, std::stoi(paidStr) != 0);
        }
    }
}

void createPayment(std::vector<Payment> &payments,
                   std::vector<Medicine> &medicines,
                   int &nextPaymentId)
{
    int patientId = 0, medId = 0, qty = 0;
    std::string method;

    std::cout << "Patient ID: ";
    if (!(std::cin >> patientId))
    {
        std::cout << "Invalid Patient ID.\n";
        clearInputBuffer();
        return;
    }

    std::cout << "Medicine ID (0 for none): ";
    if (!(std::cin >> medId))
    {
        std::cout << "Invalid Medicine ID.\n";
        clearInputBuffer();
        return;
    }

    double total = 25.0; // Base consultation fee
    if (medId != 0)
    {
        std::cout << "Quantity: ";
        if (!(std::cin >> qty))
        {
            std::cout << "Invalid quantity.\n";
            clearInputBuffer();
            return;
        }

        bool found = false;
        for (auto &m : medicines)
        {
            if (m.getId() == medId)
            {
                found = true;
                if (m.dispense(qty))
                {
                    total += m.getPrice() * qty;
                }
                else
                {
                    std::cout << "Insufficient stock; medicine not added.\n";
                }
                break;
            }
        }
        if (!found)
        {
            std::cout << "Medicine #" << medId << " not found; medicine not added.\n";
        }
    }
    clearInputBuffer();

    std::cout << "Total Amount: $" << total << "\nPayment Method (Cash/Card): ";
    std::getline(std::cin, method);
    if (method.empty())
        method = "Cash";

    Payment pay(nextPaymentId++, patientId, total, method, true);
    payments.push_back(pay);
    savePayments(payments);
    std::cout << "Payment recorded and saved to " << PAYMENTS_FILE << ".\n";
}

int main()
{
    std::vector<Patient> patients;
    std::vector<Doctor> doctors = {
        Doctor(1, "Sokha", "Cardiology", 45.0),
        Doctor(2, "Dara", "General Medicine", 25.0)};
    std::vector<Appointment> appointments;
    std::vector<Medicine> medicines = {
        Medicine(1, "Paracetamol 500mg", 3.00, 100),
        Medicine(2, "Amoxicillin 500mg", 8.50, 50)};
    std::vector<Payment> payments;

    loadPatients(patients);

    int nextPatientId = 1;
    for (const auto &p : patients)
    {
        if (p.getId() >= nextPatientId)
            nextPatientId = p.getId() + 1;
    }

    int choice = -1;
    while (true)
    {
        showMainMenu();
        if (!(std::cin >> choice))
        {
            std::cout << "Please enter a valid number.\n";
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (choice == 0)
        {
            savePatients(patients);
            std::cout << "Saved and exiting.\n";
            break;
        }

        switch (choice)
        {
        case 1:
            createPatient(patients, nextPatientId);
            break;
        case 2:
            readPatients(patients);
            break;
        case 3:
            updatePatient(patients);
            break;
        case 4:
            deletePatient(patients);
            break;
        case 5:
            for (const auto &d : doctors)
                d.display();
            break;
        case 6:
            if (appointments.empty())
                std::cout << "No appointments yet.\n";
            else
                for (const auto &a : appointments)
                    a.display();
            break;
        case 7:
            for (const auto &m : medicines)
                m.display();
            break;
        case 8:
            if (payments.empty())
                std::cout << "No payments yet.\n";
            else
                for (const auto &pay : payments)
                    pay.display();
            break;
        case 9:
            savePatients(patients);
            std::cout << "Saved patient data.\n";
            break;
        default:
            std::cout << "Invalid choice.\n";
            break;
        }
    }

    return 0;
}