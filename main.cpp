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

// Appointment class
class Appointment
{
public:
    int appointmentId;
    int patientId;
    int doctorId;
    string date;
    string timeSlot;
    string status;

    void displayAppointment()
    {
        cout << "\nAppointment ID: " << appointmentId;
        cout << "\nPatient ID: " << patientId;
        cout << "\nDoctor ID: " << doctorId;
        cout << "\nDate: " << date;
        cout << "\nTime Slot: " << timeSlot;
        cout << "\nStatus: " << status;
        cout << "\n--------------------------\n";
    }
};

// QueueToken class
class QueueToken
{
public:
    int tokenNumber;
    int patientId;
    int appointmentId;
    string status;

    void displayToken()
    {
        cout << "\nToken Number: " << tokenNumber;
        cout << "\nPatient ID: " << patientId;
        cout << "\nAppointment ID: " << appointmentId;
        cout << "\nQueue Status: " << status;
        cout << "\n--------------------------\n";
    }
};

// Consultation class - NEW
class Consultation
{
public:
    int consultationId;
    int appointmentId;
    int patientId;
    string status;
    string followUpNeeded;
    string followUpDate;

    void displayConsultation()
    {
        cout << "\nConsultation ID: " << consultationId;
        cout << "\nAppointment ID: " << appointmentId;
        cout << "\nPatient ID: " << patientId;
        cout << "\nConsultation Status: " << status;
        cout << "\nFollow-up Needed: " << followUpNeeded;

        if (followUpNeeded == "Yes")
        {
            cout << "\nFollow-up Date: " << followUpDate;
        }

        cout << "\n--------------------------\n";
    }
};

// Hospital class
class Hospital
{
private:
    Patient p[50];
    Doctor d[50];
    Appointment a[100];
    QueueToken q[100];
    Consultation c[100];

    int count = 0;
    int doctorCount = 0;
    int appointmentCount = 0;
    int tokenCount = 0;
    int consultationCount = 0;

public:

    // Add patient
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

    // Display patients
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

    // Save patient details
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

    // Book appointment
    void bookAppointment()
    {
        if (appointmentCount >= 100 || tokenCount >= 100)
        {
            cout << "Appointment or queue limit reached!\n";
            return;
        }

        int pid, did;
        int doctorIndex = -1;
        bool patientFound = false;

        cout << "\nEnter Patient ID: ";
        cin >> pid;

        cout << "Enter Doctor ID: ";
        cin >> did;

        // Check patient
        for (int i = 0; i < count; i++)
        {
            if (p[i].patientId == pid)
            {
                patientFound = true;
                break;
            }
        }

        // Find doctor
        for (int i = 0; i < doctorCount; i++)
        {
            if (d[i].doctorId == did)
            {
                doctorIndex = i;
                break;
            }
        }

        if (!patientFound)
        {
            cout << "\nPatient not found!\n";
            return;
        }

        if (doctorIndex == -1)
        {
            cout << "\nDoctor not found!\n";
            return;
        }

        if (d[doctorIndex].availableSlots <= 0)
        {
            cout << "\nNo available slots for this doctor!\n";
            return;
        }

        cin.ignore();

        cout << "Enter Appointment Date: ";
        getline(cin, a[appointmentCount].date);

        cout << "Enter Time Slot: ";
        getline(cin, a[appointmentCount].timeSlot);

        // Check duplicate doctor slot
        for (int i = 0; i < appointmentCount; i++)
        {
            if (a[i].doctorId == did &&
                a[i].date == a[appointmentCount].date &&
                a[i].timeSlot == a[appointmentCount].timeSlot &&
                a[i].status == "Booked")
            {
                cout << "\nThis time slot is already booked!\n";
                return;
            }
        }

        // Store appointment details
        a[appointmentCount].appointmentId = appointmentCount + 1;
        a[appointmentCount].patientId = pid;
        a[appointmentCount].doctorId = did;
        a[appointmentCount].status = "Booked";

        d[doctorIndex].availableSlots--;

        cout << "\nAppointment Booked Successfully!\n";
        a[appointmentCount].displayAppointment();

        // Generate queue token
        q[tokenCount].tokenNumber = tokenCount + 1;
        q[tokenCount].patientId = pid;
        q[tokenCount].appointmentId =
            a[appointmentCount].appointmentId;
        q[tokenCount].status = "Waiting";

        cout << "\nQueue Token Generated Successfully!\n";
        q[tokenCount].displayToken();

        appointmentCount++;
        tokenCount++;
    }

    // Display appointments
    void displayAppointments()
    {
        if (appointmentCount == 0)
        {
            cout << "\nNo Appointment Records Found!\n";
            return;
        }

        cout << "\nAppointment Records\n";

        for (int i = 0; i < appointmentCount; i++)
        {
            a[i].displayAppointment();
        }
    }

    // Display queue
    void displayQueue()
    {
        if (tokenCount == 0)
        {
            cout << "\nNo Queue Records Found!\n";
            return;
        }

        cout << "\nPatient Queue\n";

        for (int i = 0; i < tokenCount; i++)
        {
            q[i].displayToken();
        }
    }

    // Save appointment details
    void saveAppointments()
    {
        ofstream file("appointments.txt");

        if (!file)
        {
            cout << "Appointment file could not be opened!\n";
            return;
        }

        for (int i = 0; i < appointmentCount; i++)
        {
            file << a[i].appointmentId << endl;
            file << a[i].patientId << endl;
            file << a[i].doctorId << endl;
            file << a[i].date << endl;
            file << a[i].timeSlot << endl;
            file << a[i].status << endl;
        }

        file.close();

        cout << "\nAppointment Details Saved Successfully!\n";
    }

    // Complete consultation
    void completeConsultation()
    {
        if (consultationCount >= 100)
        {
            cout << "Consultation limit reached!\n";
            return;
        }

        if (appointmentCount == 0)
        {
            cout << "No appointments available!\n";
            return;
        }

        int id;
        int index = -1;

        cout << "\nEnter Appointment ID: ";
        cin >> id;

        // Find booked appointment
        for (int i = 0; i < appointmentCount; i++)
        {
            if (a[i].appointmentId == id &&
                a[i].status == "Booked")
            {
                index = i;
                break;
            }
        }

        if (index == -1)
        {
            cout << "\nAppointment not found or already completed!\n";
            return;
        }

        // Store consultation details
        c[consultationCount].consultationId =
            consultationCount + 1;

        c[consultationCount].appointmentId = id;

        c[consultationCount].patientId =
            a[index].patientId;

        c[consultationCount].status = "Completed";

        // Update appointment status
        a[index].status = "Completed";

        cout << "\nIs Follow-up Needed? (Yes/No): ";
        cin >> c[consultationCount].followUpNeeded;

        if (c[consultationCount].followUpNeeded == "Yes" ||
            c[consultationCount].followUpNeeded == "yes")
        {
            cin.ignore();

            cout << "Enter Follow-up Date: ";
            getline(cin, c[consultationCount].followUpDate);
        }
        else
        {
            c[consultationCount].followUpNeeded = "No";
            c[consultationCount].followUpDate = "Not Required";
        }

        // Update corresponding queue token
        for (int i = 0; i < tokenCount; i++)
        {
            if (q[i].appointmentId == id)
            {
                q[i].status = "Completed";
                break;
            }
        }

        cout << "\nConsultation Completed Successfully!\n";

        c[consultationCount].displayConsultation();

        consultationCount++;
    }

    // Display consultations
    void displayConsultations()
    {
        if (consultationCount == 0)
        {
            cout << "\nNo Consultation Records Found!\n";
            return;
        }

        cout << "\nConsultation Records\n";

        for (int i = 0; i < consultationCount; i++)
        {
            c[i].displayConsultation();
        }
    }

    // Save consultation details
    void saveConsultations()
    {
        ofstream file("consultations.txt");

        if (!file)
        {
            cout << "Consultation file could not be opened!\n";
            return;
        }

        for (int i = 0; i < consultationCount; i++)
        {
            file << c[i].consultationId << endl;
            file << c[i].appointmentId << endl;
            file << c[i].patientId << endl;
            file << c[i].status << endl;
            file << c[i].followUpNeeded << endl;
            file << c[i].followUpDate << endl;
        }

        file.close();

        cout << "\nConsultation Details Saved Successfully!\n";
    }

    // Menu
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
            cout << "6. Book Appointment\n";
            cout << "7. Display Appointments\n";
            cout << "8. Display Patient Queue\n";
            cout << "9. Save Appointment Details\n";
            cout << "10. Complete Consultation\n";
            cout << "11. Display Consultations\n";
            cout << "12. Save Consultation Details\n";
            cout << "0. Exit\n";

            cout << "\nEnter your choice: ";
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

                case 6:
                    bookAppointment();
                    break;

                case 7:
                    displayAppointments();
                    break;

                case 8:
                    displayQueue();
                    break;

                case 9:
                    saveAppointments();
                    break;

                case 10:
                    completeConsultation();
                    break;

                case 11:
                    displayConsultations();
                    break;

                case 12:
                    saveConsultations();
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

// Main function
int main()
{
    Hospital h;

    h.menu();

    return 0;
}