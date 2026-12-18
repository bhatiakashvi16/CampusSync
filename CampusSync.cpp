#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cstdlib>
using namespace std;

struct Student {
    int id;
    string name, enrollment, email, branch, year, campus, password, status;
};

struct Attendance {
    string enrollment, subject;
    int conducted, attended;
};

struct Mark {
    string enrollment, subject, assessment;
    double score, maximum;
};

struct ClassEntry {
    string day, time, subject, faculty, room, campus;
};

struct Resource {
    string subject, category, title, link, description;
};

struct Place {
    int id;
    string name, campus, type, details;
    vector<int> neighbours;
};

struct MenuItem {
    string date, meal, item;
};

struct Service {
    string name, description, link;
};

class CampusSync {
private:
    vector<Student> students;
    vector<Attendance> attendance;
    vector<Mark> marks;
    vector<ClassEntry> timetable;
    vector<Resource> resources;
    vector<Place> places;
    vector<MenuItem> messMenu;
    vector<Service> services;

    string adminPassword;
    string currentEnrollment;
    string currentCampus = "Sector 128";
    bool loggedIn = false;
    bool isAdmin = false;

    const string STUDENTS_FILE = "cs_students.txt";
    const string ATTENDANCE_FILE = "cs_attendance.txt";
    const string MARKS_FILE = "cs_marks.txt";
    const string TIMETABLE_FILE = "cs_timetable.txt";
    const string RESOURCES_FILE = "cs_resources.txt";
    const string PLACES_FILE = "cs_places.txt";
    const string MENU_FILE = "cs_mess.txt";
    const string SERVICES_FILE = "cs_services.txt";
    const string ADMIN_FILE = "cs_admin.txt";
    const string ADMIN_RESET_MARKER = "cs_admin_reset_v2.txt";
    const string DEFAULT_ADMIN_PASSWORD = "CampusAdmin123";

    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    string ask(const string& prompt) {
        string value;
        cout << prompt;
        getline(cin, value);
        return value;
    }

    int number(const string& prompt, int minimum = 0) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value && value >= minimum) {
                clearInput();
                return value;
            }
            cout << "Invalid number. Try again.\n";
            clearInput();
        }
    }

    double decimalNumber(const string& prompt, double minimum = 0) {
        double value;
        while (true) {
            cout << prompt;
            if (cin >> value && value >= minimum) {
                clearInput();
                return value;
            }
            cout << "Invalid value. Try again.\n";
            clearInput();
        }
    }

    int choice(int low, int high) {
        while (true) {
            int value = number("Enter choice: ");
            if (value >= low && value <= high) return value;
            cout << "Choose from " << low << " to " << high << ".\n";
        }
    }

    void pause() {
        cout << "\nPress Enter to continue...";
        cin.get();
    }

    int nextStudentId() const {
        int id = 1;
        for (const auto& s : students) id = max(id, s.id + 1);
        return id;
    }

    int nextPlaceId() const {
        int id = 1;
        for (const auto& p : places) id = max(id, p.id + 1);
        return id;
    }

    int studentIndexByEnrollment(const string& enrollment) const {
        for (int i = 0; i < (int)students.size(); ++i)
            if (students[i].enrollment == enrollment) return i;
        return -1;
    }

    int placeIndexById(int id) const {
        for (int i = 0; i < (int)places.size(); ++i)
            if (places[i].id == id) return i;
        return -1;
    }

    // std::quoted safely stores spaces and special characters in text files.
    void loadData() {
        // One-time reset for this regenerated version. This fixes the password
        // even if an earlier run accidentally saved terminal commands as a password.
        // After this migration, admin password changes are preserved normally.
        ifstream marker(ADMIN_RESET_MARKER);
        if (!marker) {
            adminPassword = DEFAULT_ADMIN_PASSWORD;
            ofstream adminFile(ADMIN_FILE);
            adminFile << adminPassword;
            ofstream resetMarker(ADMIN_RESET_MARKER);
            resetMarker << "CampusSync admin password initialized\n";
        } else {
            ifstream f(ADMIN_FILE);
            if (f) getline(f, adminPassword);
            if (adminPassword.empty()) {
                adminPassword = DEFAULT_ADMIN_PASSWORD;
                ofstream adminFile(ADMIN_FILE);
                adminFile << adminPassword;
            }
        }

        {
            ifstream f(STUDENTS_FILE);
            Student s;
            while (f >> s.id >> quoted(s.name) >> quoted(s.enrollment)
                     >> quoted(s.email) >> quoted(s.branch) >> quoted(s.year)
                     >> quoted(s.campus) >> quoted(s.password) >> quoted(s.status))
                students.push_back(s);
        }
        {
            ifstream f(ATTENDANCE_FILE);
            Attendance a;
            while (f >> quoted(a.enrollment) >> quoted(a.subject)
                     >> a.conducted >> a.attended) attendance.push_back(a);
        }
        {
            ifstream f(MARKS_FILE);
            Mark m;
            while (f >> quoted(m.enrollment) >> quoted(m.subject)
                     >> quoted(m.assessment) >> m.score >> m.maximum) marks.push_back(m);
        }
        {
            ifstream f(TIMETABLE_FILE);
            ClassEntry c;
            while (f >> quoted(c.day) >> quoted(c.time) >> quoted(c.subject)
                     >> quoted(c.faculty) >> quoted(c.room) >> quoted(c.campus))
                timetable.push_back(c);
        }
        {
            ifstream f(RESOURCES_FILE);
            Resource r;
            while (f >> quoted(r.subject) >> quoted(r.category) >> quoted(r.title)
                     >> quoted(r.link) >> quoted(r.description)) resources.push_back(r);
        }
        {
            ifstream f(PLACES_FILE);
            Place p;
            int count, neighbour;
            while (f >> p.id >> quoted(p.name) >> quoted(p.campus)
                     >> quoted(p.type) >> quoted(p.details) >> count) {
                p.neighbours.clear();
                for (int i = 0; i < count; ++i) {
                    if (!(f >> neighbour)) break;
                    p.neighbours.push_back(neighbour);
                }
                places.push_back(p);
            }
        }
        {
            ifstream f(MENU_FILE);
            MenuItem m;
            while (f >> quoted(m.date) >> quoted(m.meal) >> quoted(m.item))
                messMenu.push_back(m);
        }
        {
            ifstream f(SERVICES_FILE);
            Service s;
            while (f >> quoted(s.name) >> quoted(s.description) >> quoted(s.link))
                services.push_back(s);
        }
    }

    void saveStudents() const {
        ofstream f(STUDENTS_FILE);
        for (const auto& s : students)
            f << s.id << ' ' << quoted(s.name) << ' ' << quoted(s.enrollment)
              << ' ' << quoted(s.email) << ' ' << quoted(s.branch) << ' '
              << quoted(s.year) << ' ' << quoted(s.campus) << ' '
              << quoted(s.password) << ' ' << quoted(s.status) << '\n';
    }

    void saveAttendance() const {
        ofstream f(ATTENDANCE_FILE);
        for (const auto& a : attendance)
            f << quoted(a.enrollment) << ' ' << quoted(a.subject) << ' '
              << a.conducted << ' ' << a.attended << '\n';
    }

    void saveMarks() const {
        ofstream f(MARKS_FILE);
        for (const auto& m : marks)
            f << quoted(m.enrollment) << ' ' << quoted(m.subject) << ' '
              << quoted(m.assessment) << ' ' << m.score << ' ' << m.maximum << '\n';
    }

    void saveTimetable() const {
        ofstream f(TIMETABLE_FILE);
        for (const auto& c : timetable)
            f << quoted(c.day) << ' ' << quoted(c.time) << ' '
              << quoted(c.subject) << ' ' << quoted(c.faculty) << ' '
              << quoted(c.room) << ' ' << quoted(c.campus) << '\n';
    }

    void saveResources() const {
        ofstream f(RESOURCES_FILE);
        for (const auto& r : resources)
            f << quoted(r.subject) << ' ' << quoted(r.category) << ' '
              << quoted(r.title) << ' ' << quoted(r.link) << ' '
              << quoted(r.description) << '\n';
    }

    void savePlaces() const {
        ofstream f(PLACES_FILE);
        for (const auto& p : places) {
            f << p.id << ' ' << quoted(p.name) << ' ' << quoted(p.campus)
              << ' ' << quoted(p.type) << ' ' << quoted(p.details)
              << ' ' << p.neighbours.size();
            for (int id : p.neighbours) f << ' ' << id;
            f << '\n';
        }
    }

    void saveMenu() const {
        ofstream f(MENU_FILE);
        for (const auto& m : messMenu)
            f << quoted(m.date) << ' ' << quoted(m.meal) << ' '
              << quoted(m.item) << '\n';
    }

    void saveServices() const {
        ofstream f(SERVICES_FILE);
        for (const auto& s : services)
            f << quoted(s.name) << ' ' << quoted(s.description) << ' '
              << quoted(s.link) << '\n';
    }

    void showStudents(bool includePending) const {
        cout << "\n--- STUDENT DIRECTORY ---\n";
        cout << left << setw(5) << "ID" << setw(22) << "Name"
             << setw(18) << "Enrollment" << setw(12) << "Branch"
             << setw(15) << "Campus" << "Status\n";
        for (const auto& s : students) {
            if (!includePending && s.status != "Approved") continue;
            cout << left << setw(5) << s.id << setw(22) << s.name.substr(0, 20)
                 << setw(18) << s.enrollment.substr(0, 16)
                 << setw(12) << s.branch << setw(15) << s.campus << s.status << '\n';
        }
    }

    void registerStudent() {
        cout << "\n========== STUDENT REGISTRATION ==========\n";
        Student s;
        s.id = nextStudentId();
        s.name = ask("Full name: ");
        s.enrollment = ask("Enrollment number: ");
        if (s.name.empty() || s.enrollment.empty()) {
            cout << "Name and enrollment number are required.\n";
            return;
        }
        if (studentIndexByEnrollment(s.enrollment) != -1) {
            cout << "This enrollment number is already registered.\n";
            return;
        }
        s.email = ask("Email: ");
        s.branch = ask("Branch: ");
        s.year = ask("Academic year/semester: ");
        s.campus = ask("Campus: ");
        s.password = ask("Create student password: ");
        if (s.password.empty()) {
            cout << "Password cannot be empty.\n";
            return;
        }
        s.status = "Pending";
        students.push_back(s);
        saveStudents();
        cout << "\nRegistration submitted. Your account is PENDING admin approval.\n";
        cout << "Student ID: " << s.id << "\n";
    }

    void approveStudents() {
        cout << "\n--- PENDING REGISTRATIONS ---\n";
        bool found = false;
        for (const auto& s : students) {
            if (s.status == "Pending") {
                found = true;
                cout << "ID: " << s.id << " | " << s.name
                     << " | " << s.enrollment << " | " << s.branch << '\n';
            }
        }
        if (!found) {
            cout << "No pending registrations.\n";
            return;
        }
        string enrollment = ask("Enter enrollment number to approve (or 0 to cancel): ");
        if (enrollment == "0") return;
        int i = studentIndexByEnrollment(enrollment);
        if (i == -1 || students[i].status != "Pending") {
            cout << "Pending student not found.\n";
            return;
        }
        students[i].status = "Approved";
        saveStudents();
        cout << "Student approved successfully.\n";
    }

    void editStudent() {
        string enrollment = ask("Enter enrollment number: ");
        int i = studentIndexByEnrollment(enrollment);
        if (i == -1) { cout << "Student not found.\n"; return; }
        Student& s = students[i];
        cout << "Leave a field blank to keep its current value.\n";
        string v;
        v = ask("Name (" + s.name + "): "); if (!v.empty()) s.name = v;
        v = ask("Email (" + s.email + "): "); if (!v.empty()) s.email = v;
        v = ask("Branch (" + s.branch + "): "); if (!v.empty()) s.branch = v;
        v = ask("Year (" + s.year + "): "); if (!v.empty()) s.year = v;
        v = ask("Campus (" + s.campus + "): "); if (!v.empty()) s.campus = v;
        saveStudents();
        cout << "Student details updated.\n";
    }

    void deleteStudent() {
        string enrollment = ask("Enrollment number to delete: ");
        int i = studentIndexByEnrollment(enrollment);
        if (i == -1) { cout << "Student not found.\n"; return; }
        if (ask("Type DELETE to confirm: ") != "DELETE") {
            cout << "Cancelled.\n"; return;
        }
        students.erase(students.begin() + i);
        attendance.erase(remove_if(attendance.begin(), attendance.end(),
            [&](const Attendance& a) { return a.enrollment == enrollment; }), attendance.end());
        marks.erase(remove_if(marks.begin(), marks.end(),
            [&](const Mark& m) { return m.enrollment == enrollment; }), marks.end());
        saveStudents(); saveAttendance(); saveMarks();
        cout << "Student and their academic records deleted.\n";
    }

    void searchStudent() {
        string key = ask("Search by name or enrollment: ");
        bool found = false;
        for (const auto& s : students) {
            if (s.name.find(key) != string::npos || s.enrollment.find(key) != string::npos) {
                cout << "\n" << s.name << " | " << s.enrollment << " | "
                     << s.email << " | " << s.branch << " | " << s.year
                     << " | " << s.campus << " | " << s.status << '\n';
                found = true;
            }
        }
        if (!found) cout << "No matching student.\n";
    }

    void studentManagement() {
        int c;
        do {
            cout << "\n========== STUDENT MANAGEMENT ==========\n"
                 << "1. View all students\n2. Approve registration\n"
                 << "3. Edit student\n4. Delete student\n5. Search student\n6. Back\n";
            c = choice(1, 6);
            switch (c) {
                case 1: showStudents(true); break;
                case 2: approveStudents(); break;
                case 3: editStudent(); break;
                case 4: deleteStudent(); break;
                case 5: searchStudent(); break;
            }
        } while (c != 6);
    }

    void manageAttendance() {
        int c;
        do {
            cout << "\n--- ATTENDANCE MANAGEMENT ---\n1. Add record\n2. Edit record\n"
                 << "3. Delete record\n4. View all records\n5. Back\n";
            c = choice(1, 5);
            if (c == 1) {
                Attendance a;
                a.enrollment = ask("Student enrollment: ");
                if (studentIndexByEnrollment(a.enrollment) == -1) {
                    cout << "Student not found. Register and approve the student first.\n"; continue;
                }
                a.subject = ask("Subject: ");
                a.conducted = number("Classes conducted: ");
                a.attended = number("Classes attended: ");
                if (a.attended > a.conducted) { cout << "Attended cannot exceed conducted.\n"; continue; }
                attendance.push_back(a); saveAttendance();
                cout << "Attendance added.\n";
            } else if (c == 2) {
                string e = ask("Enrollment: "), sub = ask("Subject: ");
                bool found = false;
                for (auto& a : attendance) if (a.enrollment == e && a.subject == sub) {
                    a.conducted = number("New classes conducted: ");
                    a.attended = number("New classes attended: ");
                    if (a.attended > a.conducted) { cout << "Invalid values; record unchanged only if corrected next time.\n"; }
                    else { saveAttendance(); cout << "Updated.\n"; }
                    found = true; break;
                }
                if (!found) cout << "Record not found.\n";
            } else if (c == 3) {
                string e = ask("Enrollment: "), sub = ask("Subject: ");
                auto it = find_if(attendance.begin(), attendance.end(), [&](const Attendance& a) {
                    return a.enrollment == e && a.subject == sub;
                });
                if (it == attendance.end()) cout << "Record not found.\n";
                else { attendance.erase(it); saveAttendance(); cout << "Deleted.\n"; }
            } else if (c == 4) {
                for (const auto& a : attendance) {
                    double pct = a.conducted ? 100.0 * a.attended / a.conducted : 0;
                    cout << a.enrollment << " | " << a.subject << " | "
                         << a.attended << "/" << a.conducted << " | "
                         << fixed << setprecision(2) << pct << "%\n";
                }
            }
        } while (c != 5);
    }

    void manageMarks() {
        int c;
        do {
            cout << "\n--- MARKS MANAGEMENT ---\n1. Add marks\n2. Edit marks\n"
                 << "3. Delete marks\n4. View all marks\n5. Back\n";
            c = choice(1, 5);
            if (c == 1) {
                Mark m;
                m.enrollment = ask("Student enrollment: ");
                if (studentIndexByEnrollment(m.enrollment) == -1) {
                    cout << "Student not found.\n"; continue;
                }
                m.subject = ask("Subject: ");
                m.assessment = ask("Assessment name: ");
                m.maximum = decimalNumber("Maximum marks: ", 0.01);
                m.score = decimalNumber("Obtained marks: ");
                if (m.score > m.maximum) { cout << "Score cannot exceed maximum.\n"; continue; }
                marks.push_back(m); saveMarks(); cout << "Marks added.\n";
            } else if (c == 2) {
                string e = ask("Enrollment: "), sub = ask("Subject: "), assess = ask("Assessment: ");
                bool found = false;
                for (auto& m : marks) if (m.enrollment == e && m.subject == sub && m.assessment == assess) {
                    double maxMarks = decimalNumber("New maximum marks: ", 0.01);
                    double score = decimalNumber("New obtained marks: ");
                    if (score > maxMarks) cout << "Score cannot exceed maximum.\n";
                    else { m.maximum = maxMarks; m.score = score; saveMarks(); cout << "Updated.\n"; }
                    found = true; break;
                }
                if (!found) cout << "Record not found.\n";
            } else if (c == 3) {
                string e = ask("Enrollment: "), sub = ask("Subject: "), assess = ask("Assessment: ");
                auto it = find_if(marks.begin(), marks.end(), [&](const Mark& m) {
                    return m.enrollment == e && m.subject == sub && m.assessment == assess;
                });
                if (it == marks.end()) cout << "Record not found.\n";
                else { marks.erase(it); saveMarks(); cout << "Deleted.\n"; }
            } else if (c == 4) {
                for (const auto& m : marks)
                    cout << m.enrollment << " | " << m.subject << " | " << m.assessment
                         << " | " << m.score << "/" << m.maximum << '\n';
            }
        } while (c != 5);
    }

    void manageTimetable() {
        int c;
        do {
            cout << "\n--- TIMETABLE MANAGEMENT ---\n1. Add class\n2. Edit class\n"
                 << "3. Delete class\n4. View timetable\n5. Back\n";
            c = choice(1, 5);
            if (c == 1) {
                ClassEntry x;
                x.day = ask("Day: "); x.time = ask("Time: ");
                x.subject = ask("Subject: "); x.faculty = ask("Faculty: ");
                x.room = ask("Room: "); x.campus = ask("Campus: ");
                timetable.push_back(x); saveTimetable(); cout << "Class added.\n";
            } else if (c == 2) {
                string day = ask("Current day: "), time = ask("Current time: ");
                string subject = ask("Current subject: ");
                bool found = false;
                for (auto& x : timetable) if (x.day == day && x.time == time && x.subject == subject) {
                    x.day = ask("New day: "); x.time = ask("New time: ");
                    x.subject = ask("New subject: "); x.faculty = ask("New faculty: ");
                    x.room = ask("New room: "); x.campus = ask("New campus: ");
                    saveTimetable(); cout << "Updated.\n"; found = true; break;
                }
                if (!found) cout << "Class not found.\n";
            } else if (c == 3) {
                string day = ask("Day: "), time = ask("Time: "), subject = ask("Subject: ");
                auto it = find_if(timetable.begin(), timetable.end(), [&](const ClassEntry& x) {
                    return x.day == day && x.time == time && x.subject == subject;
                });
                if (it == timetable.end()) cout << "Class not found.\n";
                else { timetable.erase(it); saveTimetable(); cout << "Deleted.\n"; }
            } else if (c == 4) {
                for (const auto& x : timetable)
                    cout << x.day << " | " << x.time << " | " << x.subject << " | "
                         << x.faculty << " | " << x.room << " | " << x.campus << '\n';
            }
        } while (c != 5);
    }

    void manageResources() {
        int c;
        do {
            cout << "\n--- STUDY RESOURCES ---\n1. Add resource\n2. Edit resource\n"
                 << "3. Delete resource\n4. View resources\n5. Back\n";
            c = choice(1, 5);
            if (c == 1) {
                Resource r;
                r.subject = ask("Subject: "); r.category = ask("Category (PDF/PPT/Link/etc.): ");
                r.title = ask("Title: "); r.link = ask("File path or URL: ");
                r.description = ask("Description: ");
                resources.push_back(r); saveResources(); cout << "Resource added.\n";
            } else if (c == 2) {
                string title = ask("Current title: ");
                bool found = false;
                for (auto& r : resources) if (r.title == title) {
                    r.subject = ask("Subject: "); r.category = ask("Category: ");
                    r.title = ask("New title: "); r.link = ask("File path or URL: ");
                    r.description = ask("Description: ");
                    saveResources(); cout << "Updated.\n"; found = true; break;
                }
                if (!found) cout << "Resource not found.\n";
            } else if (c == 3) {
                string title = ask("Title to delete: ");
                auto it = find_if(resources.begin(), resources.end(), [&](const Resource& r) { return r.title == title; });
                if (it == resources.end()) cout << "Not found.\n";
                else { resources.erase(it); saveResources(); cout << "Deleted.\n"; }
            } else if (c == 4) {
                for (const auto& r : resources)
                    cout << r.subject << " | " << r.category << " | " << r.title
                         << " | " << r.link << " | " << r.description << '\n';
            }
        } while (c != 5);
    }

    void managePlaces() {
        int c;
        do {
            cout << "\n--- CAMPUS MAP MANAGEMENT ---\n1. Add location\n2. Edit location\n"
                 << "3. Delete location\n4. Connect two locations\n5. Remove connection\n"
                 << "6. View locations and connections\n7. Back\n";
            c = choice(1, 7);
            if (c == 1) {
                Place p;
                p.id = nextPlaceId();
                p.name = ask("Location/building name: ");
                p.campus = ask("Campus: ");
                p.type = ask("Type (Block/Library/Lab/Canteen/etc.): ");
                p.details = ask("Description/floor/room details: ");
                places.push_back(p); savePlaces();
                cout << "Location added with ID " << p.id << ". Add connections separately.\n";
            } else if (c == 2) {
                int id = number("Location ID: ", 1), i = placeIndexById(id);
                if (i == -1) cout << "Location not found.\n";
                else {
                    places[i].name = ask("New name: ");
                    places[i].campus = ask("Campus: ");
                    places[i].type = ask("Type: ");
                    places[i].details = ask("Details: ");
                    savePlaces(); cout << "Location updated.\n";
                }
            } else if (c == 3) {
                int id = number("Location ID to delete: ", 1), i = placeIndexById(id);
                if (i == -1) cout << "Location not found.\n";
                else {
                    places.erase(places.begin() + i);
                    for (auto& p : places)
                        p.neighbours.erase(remove(p.neighbours.begin(), p.neighbours.end(), id), p.neighbours.end());
                    savePlaces(); cout << "Location and its connections removed.\n";
                }
            } else if (c == 4 || c == 5) {
                int a = number("First location ID: ", 1);
                int b = number("Second location ID: ", 1);
                int ia = placeIndexById(a), ib = placeIndexById(b);
                if (ia == -1 || ib == -1 || a == b) { cout << "Invalid location IDs.\n"; continue; }
                if (places[ia].campus != places[ib].campus) { cout << "Connect locations within the same campus only.\n"; continue; }
                auto& edgesA = places[ia].neighbours;
                auto& edgesB = places[ib].neighbours;
                if (c == 4) {
                    if (find(edgesA.begin(), edgesA.end(), b) == edgesA.end()) edgesA.push_back(b);
                    if (find(edgesB.begin(), edgesB.end(), a) == edgesB.end()) edgesB.push_back(a);
                    cout << "Two-way path created.\n";
                } else {
                    edgesA.erase(remove(edgesA.begin(), edgesA.end(), b), edgesA.end());
                    edgesB.erase(remove(edgesB.begin(), edgesB.end(), a), edgesB.end());
                    cout << "Connection removed.\n";
                }
                savePlaces();
            } else if (c == 6) {
                for (const auto& p : places) {
                    cout << "\nID " << p.id << " | " << p.name << " | " << p.campus
                         << " | " << p.type << " | " << p.details << "\nConnected to: ";
                    for (int id : p.neighbours) {
                        int j = placeIndexById(id);
                        if (j != -1) cout << places[j].name << " (ID " << id << ")  ";
                    }
                    cout << '\n';
                }
            }
        } while (c != 7);
    }

    void navigateMap() {
        if (places.empty()) { cout << "No campus locations have been added yet.\n"; return; }
        cout << "\n--- CAMPUS LOCATIONS ---\n";
        for (const auto& p : places)
            cout << "ID " << p.id << " | " << p.name << " | " << p.campus
                 << " | " << p.type << '\n';
        int source = number("Start location ID: ", 1);
        int destination = number("Destination location ID: ", 1);
        int si = placeIndexById(source), di = placeIndexById(destination);
        if (si == -1 || di == -1) { cout << "Invalid location ID.\n"; return; }
        if (places[si].campus != places[di].campus) {
            cout << "These locations are in different campuses. Select locations in the same campus.\n";
            return;
        }

        vector<int> parent(places.size(), -1);
        vector<bool> visited(places.size(), false);
        queue<int> q;
        visited[si] = true;
        q.push(si);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (u == di) break;
            for (int neighbourId : places[u].neighbours) {
                int v = placeIndexById(neighbourId);
                if (v != -1 && !visited[v] && places[v].campus == places[si].campus) {
                    visited[v] = true;
                    parent[v] = u;
                    q.push(v);
                }
            }
        }
        if (!visited[di]) { cout << "No path found. Ask admin to connect these locations.\n"; return; }
        vector<int> path;
        for (int v = di; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        cout << "\nSuggested shortest route:\n";
        for (int i = 0; i < (int)path.size(); ++i) {
            cout << places[path[i]].name;
            if (i + 1 < (int)path.size()) cout << " -> ";
        }
        cout << "\nStops/edges: " << path.size() - 1 << '\n';
    }

    void manageMessMenu() {
        int c;
        do {
            cout << "\n--- MESS MENU MANAGEMENT ---\n1. Add item\n2. Edit item\n"
                 << "3. Delete item\n4. View menu\n5. Back\n";
            c = choice(1, 5);
            if (c == 1) {
                MenuItem m;
                m.date = ask("Date (e.g. 22-11-2026): ");
                m.meal = ask("Meal (Breakfast/Lunch/Snacks/Dinner): ");
                m.item = ask("Menu item: ");
                messMenu.push_back(m); saveMenu(); cout << "Menu item added.\n";
            } else if (c == 2) {
                string date = ask("Date: "), meal = ask("Meal: ");
                bool found = false;
                for (auto& m : messMenu) if (m.date == date && m.meal == meal) {
                    m.item = ask("Updated menu item: ");
                    saveMenu(); cout << "Updated.\n"; found = true; break;
                }
                if (!found) cout << "Menu entry not found.\n";
            } else if (c == 3) {
                string date = ask("Date: "), meal = ask("Meal: ");
                auto it = find_if(messMenu.begin(), messMenu.end(), [&](const MenuItem& m) {
                    return m.date == date && m.meal == meal;
                });
                if (it == messMenu.end()) cout << "Not found.\n";
                else { messMenu.erase(it); saveMenu(); cout << "Deleted.\n"; }
            } else if (c == 4) {
                for (const auto& m : messMenu)
                    cout << m.date << " | " << m.meal << " | " << m.item << '\n';
            }
        } while (c != 5);
    }

    void manageServices() {
        int c;
        do {
            cout << "\n--- STUDENT SERVICES MANAGEMENT ---\n1. Add service\n2. Edit service\n"
                 << "3. Delete service\n4. View services\n5. Back\n";
            c = choice(1, 5);
            if (c == 1) {
                Service s;
                s.name = ask("Service name: ");
                s.description = ask("Description: ");
                s.link = ask("URL/contact: ");
                services.push_back(s); saveServices(); cout << "Service added.\n";
            } else if (c == 2) {
                string name = ask("Current service name: ");
                bool found = false;
                for (auto& s : services) if (s.name == name) {
                    s.name = ask("New name: "); s.description = ask("Description: ");
                    s.link = ask("URL/contact: ");
                    saveServices(); cout << "Updated.\n"; found = true; break;
                }
                if (!found) cout << "Service not found.\n";
            } else if (c == 3) {
                string name = ask("Service name to delete: ");
                auto it = find_if(services.begin(), services.end(), [&](const Service& s) { return s.name == name; });
                if (it == services.end()) cout << "Not found.\n";
                else { services.erase(it); saveServices(); cout << "Deleted.\n"; }
            } else if (c == 4) {
                for (const auto& s : services)
                    cout << s.name << " | " << s.description << " | " << s.link << '\n';
            }
        } while (c != 5);
    }

    void viewAttendanceForStudent() const {
        bool found = false;
        for (const auto& a : attendance) if (a.enrollment == currentEnrollment) {
            double pct = a.conducted ? 100.0 * a.attended / a.conducted : 0;
            cout << a.subject << " | " << a.attended << "/" << a.conducted
                 << " | " << fixed << setprecision(2) << pct << "%\n";
            found = true;
        }
        if (!found) cout << "No attendance records have been entered yet.\n";
    }

    void viewMarksForStudent() const {
        bool found = false;
        for (const auto& m : marks) if (m.enrollment == currentEnrollment) {
            cout << m.subject << " | " << m.assessment << " | "
                 << m.score << "/" << m.maximum << '\n';
            found = true;
        }
        if (!found) cout << "No marks have been entered yet.\n";
    }

    void viewTimetable() const {
        bool found = false;
        for (const auto& x : timetable) if (x.campus == currentCampus) {
            cout << x.day << " | " << x.time << " | " << x.subject << " | "
                 << x.faculty << " | " << x.room << " | " << x.campus << '\n';
            found = true;
        }
        if (!found) cout << "No timetable entries for " << currentCampus << ".\n";
    }

    void viewResources() const {
        if (resources.empty()) cout << "No study resources added yet.\n";
        for (const auto& r : resources)
            cout << r.subject << " | " << r.category << " | " << r.title
                 << " | " << r.link << " | " << r.description << '\n';
    }

    void viewMessMenu() const {
        if (messMenu.empty()) cout << "No mess menu has been published yet.\n";
        for (const auto& m : messMenu)
            cout << m.date << " | " << m.meal << " | " << m.item << '\n';
    }

    void viewServices() const {
        if (services.empty()) cout << "No student services have been added yet.\n";
        for (const auto& s : services)
            cout << s.name << " | " << s.description << " | " << s.link << '\n';
    }

    void adminPanel() {
        int c;
        do {
            cout << "\n============== ADMIN DASHBOARD ==============\n"
                 << "1. Student management\n2. Attendance management\n"
                 << "3. Marks management\n4. Timetable management\n"
                 << "5. Study resources management\n6. Campus map management\n"
                 << "7. Mess menu management\n8. Student services management\n"
                 << "9. Change admin password\n10. Logout\n";
            c = choice(1, 10);
            switch (c) {
                case 1: studentManagement(); break;
                case 2: manageAttendance(); break;
                case 3: manageMarks(); break;
                case 4: manageTimetable(); break;
                case 5: manageResources(); break;
                case 6: managePlaces(); break;
                case 7: manageMessMenu(); break;
                case 8: manageServices(); break;
                case 9: {
                    string oldPass = ask("Current admin password: ");
                    if (oldPass != adminPassword) cout << "Incorrect password.\n";
                    else {
                        string p = ask("New admin password: ");
                        if (!p.empty()) {
                            adminPassword = p;
                            ofstream f(ADMIN_FILE); f << adminPassword;
                            cout << "Admin password changed.\n";
                        } else cout << "Password cannot be empty.\n";
                    }
                    break;
                }
            }
        } while (c != 10);
    }

    void studentPanel() {
        int c;
        do {
            cout << "\n============== STUDENT DASHBOARD ==============\n"
                 << "Logged in: " << currentEnrollment << "\n"
                 << "1. My attendance\n2. My marks\n3. Timetable\n"
                 << "4. Study resources\n5. Campus map/navigation\n"
                 << "6. Mess menu\n7. Student services\n8. Change campus\n9. Logout\n";
            c = choice(1, 9);
            switch (c) {
                case 1: viewAttendanceForStudent(); break;
                case 2: viewMarksForStudent(); break;
                case 3: viewTimetable(); break;
                case 4: viewResources(); break;
                case 5: navigateMap(); break;
                case 6: viewMessMenu(); break;
                case 7: viewServices(); break;
                case 8: currentCampus = ask("Enter your campus name: "); break;
            }
        } while (c != 9);
    }

    void studentLogin() {
        string enrollment = ask("Enrollment number: ");
        string password = ask("Password: ");
        int i = studentIndexByEnrollment(enrollment);
        if (i == -1) { cout << "Account not found. Please register first.\n"; return; }
        if (students[i].status != "Approved") {
            cout << "Your registration is still pending admin approval.\n"; return;
        }
        if (students[i].password != password) {
            cout << "Incorrect password.\n"; return;
        }
        currentEnrollment = enrollment;
        currentCampus = students[i].campus;
        cout << "\nWelcome, " << students[i].name << "!\n";
        studentPanel();
    }

    void adminLogin() {
        string password = ask("Admin password: ");
        if (password != adminPassword) {
            cout << "Access denied. Incorrect admin password.\n"; return;
        }
        cout << "Admin login successful.\n";
        adminPanel();
    }

public:
    CampusSync() {
        loadData();
    }

    void run() {
        int c;
        do {
            cout << "\n=============================================\n"
                 << "             CAMPUSSYNC PORTAL\n"
                 << "=============================================\n"
                 << "1. Student registration\n2. Student login\n"
                 << "3. Admin login\n4. Exit\n";
            c = choice(1, 4);
            switch (c) {
                case 1: registerStudent(); pause(); break;
                case 2: studentLogin(); pause(); break;
                case 3: adminLogin(); pause(); break;
                case 4: cout << "Thank you for using CampusSync.\n"; break;
            }
        } while (c != 4);
    }
};

int main() {
    CampusSync app;
    app.run();
    return 0;
}
