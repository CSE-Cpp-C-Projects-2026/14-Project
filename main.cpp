#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Patient class
class Patient
{
public:
    int patientId;
    string name;
    int age;
    string contact;

    void getDetails()
    {
        cout << "Enter Patient ID: ";
        cin >> patientId;

        cin.ignore();

        cout << "Enter Patient Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;

        cout << "Enter Contact Number: ";
        cin >> contact;
    }

    void displayDetails()
    {
        cout << "\nPatient ID: " << patientId;
        cout << "\nName: " << name;
        cout << "\nAge: " << age;
        cout << "\nContact: " << contact;
        cout << "\n--------------------------\n";
    }
};

// Doctor class
class Doctor
{
public:
    int doctorId;
    string doctorName;
    int departmentId;
    string departmentName;
    int availableSlots;

    void getDoctorDetails()
    {
        cout << "Enter Doctor ID: ";
        cin >> doctorId;

        cin.ignore();

        cout << "Enter Doctor Name: ";
        getline(cin, doctorName);

        cout << "Enter Department ID: ";
        cin >> departmentId;

        cin.ignore();

        cout << "Enter Department Name: ";
        getline(cin, departmentName);

        cout << "Enter Available Slots: ";
        cin >> availableSlots;
    }

    void displayDoctorDetails()
    {
        cout << "\nDoctor ID: " << doctorId;
        cout << "\nDoctor Name: " << doctorName;
        cout << "\nDepartment ID: " << departmentId;
        cout << "\nDepartment Name: " << departmentName;
        cout << "\nAvailable Slots: " << availableSlots;
        cout << "\n--------------------------\n";
    }
};

// Hospital class
class Hospital
{
private:
    Patient p[50];
    Doctor d[50];

    int count = 0;
    int doctorCount = 0;

public:
    void addPatient()
    {
        if (count >= 50)
        {
            cout << "Patient limit reached!\n";
            return;
        }

        cout << "\nEnter Patient Details\n";
        p[count].getDetails();

        count++;

        cout << "\nPatient Registered Successfully!\n";
    }

    void displayPatients()
    {
        if (count == 0)
        {
            cout << "\nNo Patient Records Found!\n";
            return;
        }

        cout << "\nPatient Records\n";

        for (int i = 0; i < count; i++)
        {
            p[i].displayDetails();
        }
    }

    void saveToFile()
    {
        ofstream file("patients.txt");

        if (!file)
        {
            cout << "File could not be opened!\n";
            return;
        }

        for (int i = 0; i < count; i++)
        {
            file << p[i].patientId << endl;
            file << p[i].name << endl;
            file << p[i].age << endl;
            file << p[i].contact << endl;
        }

        file.close();

        cout << "\nPatient Details Saved Successfully!\n";
    }

    // Add doctor
    void addDoctor()
    {
        if (doctorCount >= 50)
        {
            cout << "Doctor limit reached!\n";
            return;
        }

        cout << "\nEnter Doctor Details\n";
        d[doctorCount].getDoctorDetails();

        doctorCount++;

        cout << "\nDoctor Added Successfully!\n";
    }

    // Display doctors
    void displayDoctors()
    {
        if (doctorCount == 0)
        {
            cout << "\nNo Doctor Records Found!\n";
            return;
        }

        cout << "\nDoctor Records\n";

        for (int i = 0; i < doctorCount; i++)
        {
            d[i].displayDoctorDetails();
        }
    }

    void menu()
    {
        int choice;

        do
        {
            cout << "\n==============================\n";
            cout << " HOSPITAL MANAGEMENT SYSTEM\n";
            cout << "==============================\n";
            cout << "1. Add Patient\n";
            cout << "2. Display Patients\n";
            cout << "3. Save Patient Details\n";
            cout << "4. Add Doctor\n";
            cout << "5. Display Doctors\n";
            cout << "0. Exit\n";

            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1:
                    addPatient();
                    break;

                case 2:
                    displayPatients();
                    break;

                case 3:
                    saveToFile();
                    break;

                case 4:
                    addDoctor();
                    break;

                case 5:
                    displayDoctors();
                    break;

                case 0:
                    cout << "\nExiting Program...\n";
                    break;

                default:
                    cout << "\nInvalid Choice!\n";
            }

        } while (choice != 0);
    }
};

int main()
{
    Hospital h;

    h.menu();

    return 0;
}