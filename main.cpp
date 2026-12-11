#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <algorithm>
#include <stdexcept>
#include <cctype>
#include <cstdlib>
#include <cstdio>
using namespace std;
const int MAX_SLOTS = 8;
const string SLOT_TIME[MAX_SLOTS] = {"09:00", "09:30", "10:00", "10:30", "11:00", "11:30", "12:00", "12:30"};
enum Status { BOOKED, WAITING, CONSULTING, COMPLETED, CANCELLED };
const string STATUS_NAME[5] = {"Booked", "Waiting", "Consulting", "Completed", "Cancelled"};
const bool ALLOWED[5][5] = {
    {0, 1, 0, 0, 1},   
    {0, 0, 1, 0, 1},   
    {0, 0, 0, 1, 0},   
    {0, 0, 0, 0, 0},   
    {0, 0, 0, 0, 0}    
};
void saveAll();
void line(char ch = '-', int n = 70);   
string readLine(string msg);
string readText(string msg);
int readInt(string msg, int low, int high);
double readAmount(string msg, double low, double high);
string readPhone();
string readDate(string msg);

inline string lower(string s) {
    for (char &c : s) c = tolower(c);
    return s;
}
template <class T>
string show(T value) {
    ostringstream out;
    out << value;
    return out.str();
}
template <>
string show<double>(double value) {
    ostringstream out;
    out << "Rs." << fixed << setprecision(2) << value;
    return out.str();
}
class Person {                       
protected:
    int id;
    string name, phone;
    static int total;
public:
    Person() : id(0) { total++; }
    Person(int id, string name, string phone) : id(id), name(name), phone(phone) { total++; }
    Person(const Person &p) : id(p.id), name(p.name), phone(p.phone) { total++; }
    Person &operator=(const Person &) = default;
    virtual ~Person() { total--; }
    int getId() const { return id; }
    string getName() const { return name; }
    string getPhone() const { return phone; }
    void setContact(string name, string phone) {
        this->name = name;
        this->phone = phone;
    }
    static int getTotal() { return total; }
    virtual void display() const = 0;
};
int Person::total = 0;

class Patient : public Person {
    int age;
    string gender, address;
public:
    Patient() : Person(), age(0) {}
    Patient(int id, string name, string phone, int age, string gender, string address)
        : Person(id, name, phone), age(age), gender(gender), address(address) {}
    void setDetails(int a, string g, string ad) { age = a; gender = g; address = ad; }
    void display() const override {
        cout << "Patient " << id << " | " << name << " | " << phone << " | Age " << age
             << " | " << gender << " | " << address << endl;
    }
    string toText() const {
        return show(id) + "|" + name + "|" + phone + "|" + show(age) + "|" + gender + "|" + address;
    }
};

class Doctor : public Person {
    int deptId, maxSlots;
    double fee;
    bool available;
public:
    Doctor() : Person(), deptId(0), maxSlots(0), fee(0), available(false) {}
    Doctor(int id, string name, string phone, int deptId, int maxSlots, double fee, bool available)
        : Person(id, name, phone), deptId(deptId), maxSlots(maxSlots), fee(fee), available(available) {}
    int getDept() const { return deptId; }
    int getMaxSlots() const { return maxSlots; }
    double getFee() const { return fee; }
    bool isAvailable() const { return available; }
    void setDetails(int d, int m, double f, bool a) { deptId = d; maxSlots = m; fee = f; available = a; }
    void display() const override {
        cout << "Doctor " << id << " | Dr. " << name << " | " << phone << " | Dept " << deptId
             << " | Slots/day " << maxSlots << " | Fee " << show(fee)
             << " | " << (available ? "Available" : "On leave") << endl;
    }
    string toText() const {
        return show(id) + "|" + name + "|" + phone + "|" + show(deptId) + "|" + show(maxSlots)
               + "|" + to_string(fee) + "|" + show((int)available);
    }
};

struct Department {
    int id;
    string name;
    int getId() const { return id; }
    void display() const { cout << "Department " << id << " | " << name << endl; }
};

class Bill {
    double fee, paid;
public:
    Bill(double f = 0, double p = 0) : fee(f), paid(p) {}
    double due() const { return fee - paid; }
    double getPaid() const { return paid; }
    void pay(double amount) {
        if (amount <= 0 || amount > due()) throw invalid_argument("Amount must be above 0 and not more than the due");
        paid += amount;
    }
    void clear() { fee = paid = 0; }
    friend void printBill(const Bill &b);
    friend void writeBill(ofstream &out, const Bill &b);
};
void printBill(const Bill &b) {
    cout << "Fee " << show(b.fee) << " | Paid " << show(b.paid) << " | Due " << show(b.due()) << endl;
}
template <class T>
void writeValue(ofstream &out, const T &v) { out.write(reinterpret_cast<const char *>(&v), sizeof(T)); }
template <class T>
void readValue(ifstream &in, T &v) { in.read(reinterpret_cast<char *>(&v), sizeof(T)); }
void writeString(ofstream &out, const string &s) {
    int len = s.size();
    writeValue(out, len);
    out.write(s.c_str(), len);
}
void readString(ifstream &in, string &s) {
    int len = 0;
    readValue(in, len);
    if (!in || len < 0 || len > 100) throw runtime_error("Appointment file is damaged");
    s.resize(len);
    if (len > 0) in.read(&s[0], len);
}
void writeBill(ofstream &out, const Bill &b) {
    writeValue(out, b.fee);
    writeValue(out, b.paid);
}

struct Appointment {
    int id = 0, patientId = 0, doctorId = 0, slot = 0, token = 0, followUpOf = 0;
    string date;
    Status status = BOOKED;
    Bill bill;
    int getId() const { return id; }
    void changeStatus(Status next) {
        if (!ALLOWED[status][next])
            throw logic_error("Cannot change status from " + STATUS_NAME[status] + " to " + STATUS_NAME[next]);
        status = next;
    }
    bool operator<(const Appointment &other) const {     
        if (date != other.date) return date < other.date;
        return slot < other.slot;
    }
    bool operator==(const Appointment &o) const {
        return id == o.id && patientId == o.patientId && doctorId == o.doctorId && slot == o.slot
               && token == o.token && followUpOf == o.followUpOf && date == o.date && status == o.status
               && bill.due() == o.bill.due() && bill.getPaid() == o.bill.getPaid();
    }
    void display() const {
        cout << "Appt " << id << " | Patient " << patientId << " | Doctor " << doctorId << " | " << date
             << " " << SLOT_TIME[slot - 1] << " | " << STATUS_NAME[status] << " | Token " << token
             << " | Due " << show(bill.due());
        if (followUpOf != 0) cout << " | Follow-up of " << followUpOf;
        cout << endl;
    }
};

template <class T>
class Repository {                  
public:
    vector<T> items;
    T *find(int id) {
        auto it = find_if(items.begin(), items.end(), [id](const T &x) { return x.getId() == id; });
        return it == items.end() ? nullptr : &(*it);
    }
    T &need(int id, string what) {
        T *p = find(id);
        if (p == nullptr) throw runtime_error(what + " not found: " + show(id));
        return *p;
    }
    void add(const T &item) {
        if (find(item.getId()) != nullptr) throw runtime_error("Duplicate ID " + show(item.getId()));
        items.push_back(item);
    }
    void displayAll() const {
        if (items.empty()) cout << "No records found.\n";
        for (const T &x : items) x.display();
    }
    int newId() {
        int id = readInt("New ID (1-99999): ", 1, 99999);
        if (find(id) != nullptr) throw runtime_error("Duplicate ID " + show(id));
        return id;
    }
};

Repository<Patient> patients;
Repository<Doctor> doctors;
Repository<Department> departments;
Repository<Appointment> appts;
list<string> history;               
void line(char ch, int n) { cout << string(n, ch) << endl; }
string readLine(string msg) {
    cout << msg;
    string s;
    if (!getline(cin, s)) {        
        saveAll();
        exit(0);
    }
    size_t a = s.find_first_not_of(" \t\r"), b = s.find_last_not_of(" \t\r");
    return a == string::npos ? "" : s.substr(a, b - a + 1);
}
string readText(string msg) {
    string s = readLine(msg);
    if (s.empty()) throw invalid_argument("This field cannot be blank");
    if (s.size() > 50 || s.find('|') != string::npos)
        throw invalid_argument("Use at most 50 characters and no '|' symbol");
    return s;
}
int readInt(string msg, int low, int high) {
    string s = readText(msg);
    if (s.size() > 9 || s.find_first_not_of("0123456789") != string::npos)
        throw invalid_argument("Enter a positive whole number");
    int n = stoi(s);
    if (n < low || n > high) throw out_of_range("Value must be between " + show(low) + " and " + show(high));
    return n;
}
double readAmount(string msg, double low, double high) {
    string s = readText(msg);
    if (s.find_first_not_of("0123456789.") != string::npos || count(s.begin(), s.end(), '.') > 1 || s == ".")
        throw invalid_argument("Enter a valid positive amount");
    double d = stod(s);
    if (d < low || d > high) throw out_of_range("Amount must be between " + show(low) + " and " + show(high));
    return d;
}
string readPhone() {
    string s = readText("Phone (10 digits): ");
    if (s.size() != 10 || s.find_first_not_of("0123456789") != string::npos)
        throw invalid_argument("Phone number must have exactly 10 digits");
    return s;
}
string readDate(string msg) {
    string s = readText(msg + " (YYYY-MM-DD): ");
    bool ok = s.size() == 10 && s[4] == '-' && s[7] == '-';
    for (int i = 0; ok && i < 10; i++)
        if (i != 4 && i != 7 && !isdigit(s[i])) ok = false;
    if (!ok) throw invalid_argument("Date format must be YYYY-MM-DD");
    int y = stoi(s.substr(0, 4)), m = stoi(s.substr(5, 2)), d = stoi(s.substr(8, 2));
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0)) days[1] = 29;
    if (y < 2026 || y > 2030 || m < 1 || m > 12 || d < 1 || d > days[m - 1])
        throw out_of_range("Invalid date (year must be 2026-2030)");
    return s;
}
void inputPatient(Patient &p) {
    string name = readText("Name: ");
    string phone = readPhone();
    int age = readInt("Age (1-120): ", 1, 120);
    string gender = lower(readText("Gender (M/F/O): "));
    if (gender != "m" && gender != "f" && gender != "o") throw invalid_argument("Gender must be M, F or O");
    string address = readText("Address: ");
    p.setContact(name, phone);       
    p.setDetails(age, string(1, toupper(gender[0])), address);
}
void patientMenu() {
    cout << "\n1.Add 2.Modify 3.Search by ID 4.Search by name 5.Display all (sorted by name)\n";
    int ch = readInt("Choice: ", 1, 5);
    if (ch == 1) {
        int id = patients.newId();
        Patient p(id, "", "", 0, "", "");
        inputPatient(p);
        patients.add(p);
        cout << "Patient saved with ID " << id << endl;
    } else if (ch == 2) {
        Patient &p = patients.need(readInt("Patient ID: ", 1, 99999), "Patient");
        inputPatient(p);
        cout << "Patient updated.\n";
    } else if (ch == 3) {
        patients.need(readInt("Patient ID: ", 1, 99999), "Patient").display();
    } else if (ch == 4) {
        string key = lower(readText("Name or part of name: "));
        int found = 0;
        for (const Patient &p : patients.items)
            if (lower(p.getName()).find(key) != string::npos) { p.display(); found++; }
        if (found == 0) cout << "No matching patient.\n";
    } else {
        vector<Patient> copy = patients.items;
        sort(copy.begin(), copy.end(), [](const Patient &a, const Patient &b) {
            return lower(a.getName()) < lower(b.getName());
        });
        if (copy.empty()) cout << "No records found.\n";
        for (const Patient &p : copy) p.display();
    }
}
void departmentMenu() {
    cout << "\n1.Add 2.Modify 3.Search 4.Display all\n";
    int ch = readInt("Choice: ", 1, 4);
    if (ch == 1) {
        int id = departments.newId();
        string name = readText("Department name: ");
        departments.add({id, name});
        cout << "Department saved.\n";
    } else if (ch == 2) {
        Department &d = departments.need(readInt("Department ID: ", 1, 99999), "Department");
        d.name = readText("New name: ");
        cout << "Department updated.\n";
    } else if (ch == 3) {
        departments.need(readInt("Department ID: ", 1, 99999), "Department").display();
    } else departments.displayAll();
}
void inputDoctor(Doctor &d) {
    string name = readText("Name (without Dr.): ");
    string phone = readPhone();
    int dept = readInt("Department ID: ", 1, 99999);
    departments.need(dept, "Department");
    int slots = readInt("Slots per day (1-8): ", 1, MAX_SLOTS);
    double fee = readAmount("Consultation fee: ", 1, 10000);
    bool available = readInt("Available? (1=Yes 0=No): ", 0, 1) == 1;
    d.setContact(name, phone);
    d.setDetails(dept, slots, fee, available);
}
void doctorMenu() {
    cout << "\n1.Add 2.Modify 3.Search 4.Display all 5.Free slots\n";
    int ch = readInt("Choice: ", 1, 5);
    if (ch == 1) {
        int id = doctors.newId();
        Doctor d(id, "", "", 0, 0, 0, false);
        inputDoctor(d);
        doctors.add(d);
        cout << "Doctor saved with ID " << id << endl;
    } else if (ch == 2) {
        Doctor &d = doctors.need(readInt("Doctor ID: ", 1, 99999), "Doctor");
        inputDoctor(d);
        cout << "Doctor updated. Existing appointments are kept.\n";
    } else if (ch == 3) {
        doctors.need(readInt("Doctor ID: ", 1, 99999), "Doctor").display();
    } else if (ch == 4) {
        doctors.displayAll();
    } else {
        Doctor &d = doctors.need(readInt("Doctor ID: ", 1, 99999), "Doctor");
        string date = readDate("Date");
        if (!d.isAvailable()) throw runtime_error("Doctor is not available");
        for (int s = 1; s <= d.getMaxSlots(); s++) {
            bool taken = any_of(appts.items.begin(), appts.items.end(), [&](const Appointment &a) {
                return a.doctorId == d.getId() && a.date == date && a.slot == s && a.status != CANCELLED;
            });
            cout << s << ". " << SLOT_TIME[s - 1] << (taken ? "  Booked" : "  Free") << endl;
        }
    }
}
void checkSlot(int patientId, int doctorId, const string &date, int slot, int skipId = 0) {
    Doctor &d = doctors.need(doctorId, "Doctor");
    if (!d.isAvailable()) throw runtime_error("Doctor is not available");
    if (slot > d.getMaxSlots())
        throw out_of_range("This doctor has only " + show(d.getMaxSlots()) + " slots per day");
    for (const Appointment &a : appts.items) {
        if (a.id == skipId || a.status == CANCELLED || a.date != date) continue;
        if (a.doctorId == doctorId && a.slot == slot) throw runtime_error("Slot already booked");
        if (a.patientId == patientId && a.slot == slot) throw runtime_error("Patient has another booking at this time");
        if (a.patientId == patientId && a.doctorId == doctorId)
            throw runtime_error("Patient already booked with this doctor on this date");
    }
}
void book(int patientId, int doctorId, string after = "", int followUpOf = 0) {
    patients.need(patientId, "Patient");
    Doctor &d = doctors.need(doctorId, "Doctor");
    Appointment a;
    a.date = readDate("Appointment date");
    if (!after.empty() && a.date <= after) throw invalid_argument("Follow-up date must be after " + after);
    a.slot = readInt("Slot number (1-8): ", 1, MAX_SLOTS);
    checkSlot(patientId, doctorId, a.date, a.slot);
    a.id = 1001;
    for (const Appointment &x : appts.items) a.id = max(a.id, x.id + 1);
    a.patientId = patientId;
    a.doctorId = doctorId;
    a.followUpOf = followUpOf;
    a.bill = Bill(d.getFee());
    appts.add(a);
    history.push_back("Booked appointment " + show(a.id));
    cout << "Booked. Appointment ID " << a.id << ", Fee " << show(d.getFee()) << endl;
}
Appointment &askAppointment() {
    return appts.need(readInt("Appointment ID: ", 1, 999999), "Appointment");
}
void appointmentMenu() {
    cout << "\n1.Book 2.Reschedule 3.Cancel 4.Search 5.Payment 6.Book follow-up\n";
    int ch = readInt("Choice: ", 1, 6);
    if (ch == 1) {
        int p = readInt("Patient ID: ", 1, 99999);
        patients.need(p, "Patient");
        int d = readInt("Doctor ID: ", 1, 99999);
        book(p, d);
        return;
    }
    Appointment &a = askAppointment();
    if (ch == 2) {
        if (a.status != BOOKED) throw logic_error("Only a Booked appointment can be rescheduled");
        string date = readDate("New date");
        int slot = readInt("New slot (1-8): ", 1, MAX_SLOTS);
        checkSlot(a.patientId, a.doctorId, date, slot, a.id);
        a.date = date;
        a.slot = slot;
        history.push_back("Rescheduled appointment " + show(a.id));
        cout << "Rescheduled.\n";
    } else if (ch == 3) {
        a.changeStatus(CANCELLED);
        double refund = a.bill.getPaid();
        a.bill.clear();
        a.token = 0;
        history.push_back("Cancelled appointment " + show(a.id));
        cout << "Cancelled. Slot is free again. Refund " << show(refund) << endl;
    } else if (ch == 4) {
        a.display();
        printBill(a.bill);
    } else if (ch == 5) {
        if (a.status == CANCELLED) throw logic_error("Cannot pay for a cancelled appointment");
        printBill(a.bill);
        if (a.bill.due() <= 0) throw logic_error("Bill is already fully paid");
        a.bill.pay(readAmount("Amount to pay: ", 0, 10000));
        printBill(a.bill);
    } else {
        if (a.status != COMPLETED) throw logic_error("Follow-up is allowed only after completion");
        int oldId = a.id, p = a.patientId, d = a.doctorId;
        string date = a.date;       // copies, because booking can move the vector
        book(p, d, date, oldId);
    }
}
queue<int> makeQueue(int doctorId, const string &date) {
    vector<pair<int, int>> order;    
    for (const Appointment &a : appts.items)
        if (a.doctorId == doctorId && a.date == date && a.status == WAITING) order.push_back({a.token, a.id});
    sort(order.begin(), order.end());
    queue<int> q;
    for (auto &item : order) q.push(item.second);
    return q;
}
void queueMenu() {
    cout << "\n1.Check-in (get token) 2.View doctor queue 3.Call next 4.Complete 5.View department queue\n";
    int ch = readInt("Choice: ", 1, 5);
    if (ch == 1) {
        Appointment &a = askAppointment();
        a.changeStatus(WAITING);
        int last = 0;
        for (const Appointment &x : appts.items)
            if (x.doctorId == a.doctorId && x.date == a.date) last = max(last, x.token);
        a.token = last + 1;
        cout << "Checked in. Token number " << a.token << endl;
    } else if (ch == 2 || ch == 3) {
        int id = readInt("Doctor ID: ", 1, 99999);
        doctors.need(id, "Doctor");
        string date = readDate("Date");
        queue<int> q = makeQueue(id, date);
        if (q.empty()) { cout << "No patients waiting.\n"; return; }
        if (ch == 2) {
            while (!q.empty()) {
                appts.need(q.front(), "Appointment").display();
                q.pop();
            }
            return;
        }
        for (const Appointment &a : appts.items)
            if (a.doctorId == id && a.date == date && a.status == CONSULTING)
                throw logic_error("Complete appointment " + show(a.id) + " first");
        Appointment &next = appts.need(q.front(), "Appointment");
        next.changeStatus(CONSULTING);
        cout << "Now calling token " << next.token << " (Appointment " << next.id << ")\n";
    } else if (ch == 4) {
        Appointment &a = askAppointment();
        a.changeStatus(COMPLETED);
        history.push_back("Completed appointment " + show(a.id));
        cout << "Consultation completed.\n";
    } else {
        int dept = readInt("Department ID: ", 1, 99999);
        departments.need(dept, "Department");
        string date = readDate("Date");
        int shown = 0;
        for (const Doctor &d : doctors.items) {
            if (d.getDept() != dept) continue;
            for (queue<int> q = makeQueue(d.getId(), date); !q.empty(); q.pop(), shown++)
                appts.need(q.front(), "Appointment").display();
        }
        if (shown == 0) cout << "No patients waiting.\n";
    }
}
typedef bool (*Filter)(const Appointment &, const string &);   
bool byDate(const Appointment &a, const string &key) { return a.date == key; }
bool byStatus(const Appointment &a, const string &key) { return lower(STATUS_NAME[a.status]) == lower(key); }
bool byPatient(const Appointment &a, const string &key) { return show(a.patientId) == key; }
bool byDoctor(const Appointment &a, const string &key) { return show(a.doctorId) == key; }
bool pendingPay(const Appointment &a, const string &) { return a.bill.due() > 0; }

void printList(const vector<Appointment> &data) {           
    if (data.empty()) cout << "No matching records.\n";
    for (const Appointment &a : data) a.display();
}
void printList(Filter match, const string &key) {
    vector<Appointment> result;
    for (const Appointment &a : appts.items)
        if (match(a, key)) result.push_back(a);
    sort(result.begin(), result.end());                     
    printList(result);
    cout << "Total: " << result.size() << endl;
}
double totalCollected(const vector<Appointment> &data, size_t i = 0) {
    if (i >= data.size()) return 0;
    return data[i].bill.getPaid() + totalCollected(data, i + 1);
}
void workloadReport() {
    int n = doctors.items.size();
    if (n == 0) { cout << "No doctors found.\n"; return; }
    int *load = new int[n]();       // dynamic array
    for (int i = 0; i < n; i++) {
        int id = doctors.items[i].getId();
        set<int> seen;              // different patients of this doctor
        for (const Appointment &a : appts.items)
            if (a.doctorId == id && a.status != CANCELLED) {
                (*(load + i))++;    // pointer arithmetic
                seen.insert(a.patientId);
            }
        cout << "Dr. " << doctors.items[i].getName() << " : " << *(load + i)
             << " appointments, " << seen.size() << " patients\n";
    }
    int *busy = max_element(load, load + n);
    if (*busy > 0) cout << "Busiest doctor: Dr. " << doctors.items[busy - load].getName() << endl;
    delete[] load;
}
void departmentSummary() {
    int rows = departments.items.size();
    if (rows == 0) { cout << "No departments found.\n"; return; }
    vector<vector<int>> table(rows, vector<int>(5, 0));     // 2D: department x status
    map<int, int> rowOfDept;
    for (int i = 0; i < rows; i++) rowOfDept[departments.items[i].id] = i;
    for (const Appointment &a : appts.items) {
        Doctor *d = doctors.find(a.doctorId);
        if (d != nullptr && rowOfDept.count(d->getDept())) table[rowOfDept[d->getDept()]][a.status]++;
    }
    cout << left << setw(18) << "Department";
    for (const string &s : STATUS_NAME) cout << setw(11) << s;
    cout << endl;
    for (int i = 0; i < rows; i++) {
        cout << setw(18) << departments.items[i].name;
        for (int value : table[i]) cout << setw(11) << value;
        cout << endl;
    }
    cout << right;
}
void sortReport() {
    cout << "Sort by 1.Date 2.Patient ID 3.Due amount 4.Status\n";
    int ch = readInt("Choice: ", 1, 4);
    vector<Appointment> data = appts.items;
    if (ch == 1) sort(data.begin(), data.end());
    else if (ch == 2) sort(data.begin(), data.end(), [](const Appointment &a, const Appointment &b) {
        return a.patientId < b.patientId; });
    else if (ch == 3) sort(data.begin(), data.end(), [](const Appointment &a, const Appointment &b) {
        return a.bill.due() > b.bill.due(); });
    else sort(data.begin(), data.end(), [](const Appointment &a, const Appointment &b) {
        return a.status < b.status; });
    printList(data);
}
void showPeople() {
    vector<Person *> people;        // base class pointers
    for (Patient &p : patients.items) people.push_back(&p);
    for (Doctor &d : doctors.items) people.push_back(&d);
    if (people.empty()) cout << "No records found.\n";
    for (Person *p : people) p->display();          // runtime polymorphism
    cout << "Person objects in memory: " << Person::getTotal() << endl;
}
void reportMenu() {
    cout << "\n1.Daily appointments  2.Waiting patients  3.Cancellations  4.Doctor workload\n"
         << "5.Pending payments    6.Department summary 7.Collection total\n"
         << "8.Filter appointments 9.Sort appointments  10.All people  11.Session history\n";
    int ch = readInt("Choice: ", 1, 11);
    if (ch == 1) printList(byDate, readDate("Date"));
    else if (ch == 2) printList(byStatus, "Waiting");
    else if (ch == 3) {
        stack<Appointment> s;       // latest booking is shown first
        for (const Appointment &a : appts.items)
            if (a.status == CANCELLED) s.push(a);
        cout << "Cancelled appointments: " << s.size() << endl;
        if (s.empty()) cout << "No matching records.\n";
        for (; !s.empty(); s.pop()) s.top().display();
    }
    else if (ch == 4) workloadReport();
    else if (ch == 5) printList(pendingPay, "");
    else if (ch == 6) departmentSummary();
    else if (ch == 7) cout << "Total collected: " << show(totalCollected(appts.items)) << endl;
    else if (ch == 8) {
        cout << "Filter by 1.Status 2.Patient ID 3.Doctor ID\n";
        Filter filters[3] = {byStatus, byPatient, byDoctor};  // array of function pointers
        int f = readInt("Choice: ", 1, 3);
        printList(filters[f - 1], readText("Value: "));
    }
    else if (ch == 9) sortReport();
    else if (ch == 10) showPeople();
    else {
        if (history.empty()) cout << "Nothing done yet.\n";
        for (list<string>::iterator it = history.begin(); it != history.end(); ++it) cout << *it << endl;
    }
}

// ---------- file handling ----------
template <class T>
void saveText(const string &file, const vector<T> &data) {
    ofstream out(file);
    if (!out) throw runtime_error("Cannot open " + file + " for writing");
    for (const T &x : data) out << x.toText() << '\n';
    if (!out) throw runtime_error("Writing failed for " + file);
}
vector<string> split(const string &text) {
    vector<string> parts;
    stringstream ss(text);
    string part;
    while (getline(ss, part, '|')) parts.push_back(part);
    return parts;
}
// reads a text file and returns the fields of every line
vector<vector<string>> loadText(const string &file, size_t fields) {
    vector<vector<string>> rows;
    ifstream in(file);
    if (!in) {
        cout << "Note: " << file << " not found, starting with no records.\n";
        return rows;
    }
    string text;
    while (getline(in, text)) {
        vector<string> p = split(text);
        if (p.size() != fields) throw runtime_error("Damaged line in " + file);
        rows.push_back(p);
    }
    return rows;
}
void saveBinary(const string &file) {
    ofstream out(file, ios::binary);
    if (!out) throw runtime_error("Cannot open " + file + " for writing");
    for (const Appointment &a : appts.items) {
        writeValue(out, a.id);
        writeValue(out, a.patientId);
        writeValue(out, a.doctorId);
        writeValue(out, a.slot);
        writeValue(out, a.token);
        writeValue(out, a.followUpOf);
        writeString(out, a.date);
        writeValue(out, a.status);
        writeBill(out, a.bill);
    }
    if (!out) throw runtime_error("Writing failed for " + file);
}
vector<Appointment> loadBinary(const string &file) {
    vector<Appointment> data;
    ifstream in(file, ios::binary);
    if (!in) {
        cout << "Note: " << file << " not found, starting with no records.\n";
        return data;
    }
    while (in.peek() != EOF) {
        Appointment a;
        double fee = 0, paid = 0;
        readValue(in, a.id);
        readValue(in, a.patientId);
        readValue(in, a.doctorId);
        readValue(in, a.slot);
        readValue(in, a.token);
        readValue(in, a.followUpOf);
        readString(in, a.date);
        readValue(in, a.status);
        readValue(in, fee);
        readValue(in, paid);
        if (!in || a.slot < 1 || a.slot > MAX_SLOTS || a.status < BOOKED || a.status > CANCELLED)
            throw runtime_error(file + " is damaged");
        a.bill = Bill(fee, paid);
        data.push_back(a);
    }
    return data;
}
void saveAll() {
    try {
        saveText("p14_patients.txt", patients.items);
        saveText("p14_doctors.txt", doctors.items);
        ofstream out("p14_departments.txt");
        if (!out) throw runtime_error("Cannot open p14_departments.txt");
        for (const Department &d : departments.items) out << d.id << '|' << d.name << '\n';
        saveBinary("p14_appointments.dat");
        cout << "\nData saved.\n";
    } catch (const exception &e) {
        cout << "Save error: " << e.what() << endl;
    }
}
void loadAll() {
    try {
        for (auto &p : loadText("p14_departments.txt", 2)) departments.add({stoi(p[0]), p[1]});
        for (auto &p : loadText("p14_patients.txt", 6))
            patients.add(Patient(stoi(p[0]), p[1], p[2], stoi(p[3]), p[4], p[5]));
        for (auto &p : loadText("p14_doctors.txt", 7))
            doctors.add(Doctor(stoi(p[0]), p[1], p[2], stoi(p[3]), stoi(p[4]), stod(p[5]), p[6] == "1"));
        appts.items = loadBinary("p14_appointments.dat");
    } catch (const exception &e) {
        cout << "Load error: " << e.what() << endl;
        throw;                       // rethrow so that main can stop safely
    }
}
void verifyBinary() {
    saveBinary("p14_appointments.dat");
    vector<Appointment> copy = loadBinary("p14_appointments.dat");
    bool same = copy.size() == appts.items.size() && equal(copy.begin(), copy.end(), appts.items.begin());
    cout << copy.size() << " records read back. " << (same ? "All fields match." : "Mismatch found!") << endl;
}

// keeps the damaged data as .bak files and starts with empty records
void backupFiles() {
    const string files[4] = {"p14_patients.txt", "p14_doctors.txt", "p14_departments.txt", "p14_appointments.dat"};
    for (const string &f : files) {
        remove((f + ".bak").c_str());
        rename(f.c_str(), (f + ".bak").c_str());
    }
    patients.items.clear();
    doctors.items.clear();
    departments.items.clear();
    appts.items.clear();
}

int main() {
    try {
        loadAll();
    } catch (const exception &) {
        backupFiles();
        cout << "Old data was kept as .bak files. Starting with no records.\n";
    }
    while (true) {
        cout << endl;
        line('=');
        cout << "   HOSPITAL APPOINTMENT AND QUEUE MANAGEMENT\n";
        line('=');
        cout << "1.Patients  2.Departments  3.Doctors  4.Appointments\n"
             << "5.Queue     6.Reports      7.Verify binary file  0.Save & Exit\n";
        line();
        try {
            int choice = readInt("Enter choice: ", 0, 7);
            switch (choice) {
                case 1: patientMenu(); break;
                case 2: departmentMenu(); break;
                case 3: doctorMenu(); break;
                case 4: appointmentMenu(); break;
                case 5: queueMenu(); break;
                case 6: reportMenu(); break;
                case 7: verifyBinary(); break;
                case 0: saveAll(); return 0;
            }
        } catch (const exception &e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}