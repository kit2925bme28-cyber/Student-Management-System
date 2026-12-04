
#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include <limits>
using namespace std;

struct Student {
    int id;
    string name;
    int age;
    string department;
    float marks;
};

// Add Student
void addStudent() {
    Student s;
    int existingID;

    cout << "\nEnter Student ID: ";
    cin >> s.id;

    ifstream check("students.txt");

    while (check >> existingID) {
        check.ignore(numeric_limits<streamsize>::max(), '\n');

        string name, department;
        int age;
        float marks;

        getline(check, name);
        check >> age;
        check.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(check, department);
        check >> marks;

        if (existingID == s.id) {
            cout << "\nStudent ID already exists!\n";
            return;
        }
    }
    check.close();

    cout << "Enter Name: ";
    getline(cin >> ws, s.name);

    cout << "Enter Age: ";
    cin >> s.age;

    cout << "Enter Department: ";
    getline(cin >> ws, s.department);

    cout << "Enter Marks: ";
    cin >> s.marks;

    ofstream file("students.txt", ios::app);

    file << s.id << '\n'
         << s.name << '\n'
         << s.age << '\n'
         << s.department << '\n'
         << s.marks << '\n';

    file.close();

    cout << "\nStudent added successfully!\n";
}

// Display Students
void displayStudents() {
    Student s;
    ifstream file("students.txt");

    if (!file) {
        cout << "\nNo student records found.\n";
        return;
    }

    bool found = false;

    cout << "\n========== STUDENT RECORDS ==========\n";

    while (file >> s.id) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, s.name);
        file >> s.age;
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, s.department);
        file >> s.marks;
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nStudent ID : " << s.id;
        cout << "\nName       : " << s.name;
        cout << "\nAge        : " << s.age;
        cout << "\nDepartment : " << s.department;
        cout << "\nMarks      : " << s.marks;
        cout << "\n-------------------------------------\n";

        found = true;
    }

    if (!found)
        cout << "No records available.\n";

    file.close();
}

// Update Student
void updateStudent() {
    Student s;
    int id;
    bool found = false;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    cout << "\nEnter Student ID to update: ";
    cin >> id;

    while (file >> s.id) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, s.name);
        file >> s.age;
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, s.department);
        file >> s.marks;
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        if (s.id == id) {
            found = true;

            cout << "Enter New Name: ";
            getline(cin >> ws, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;

            cout << "Enter New Department: ";
            getline(cin >> ws, s.department);

            cout << "Enter New Marks: ";
            cin >> s.marks;
        }

        temp << s.id << '\n'
             << s.name << '\n'
             << s.age << '\n'
             << s.department << '\n'
             << s.marks << '\n';
    }

    file.close();
    temp.close();

    if (found) {
        if (remove("students.txt") != 0 ||
            rename("temp.txt", "students.txt") != 0) {
            cout << "\nError saving updated records.\n";
            return;
        }
        cout << "\nStudent updated successfully!\n";
    } else {
        remove("temp.txt");
        cout << "\nStudent ID not found.\n";
    }
}

// Delete Student
void deleteStudent() {
    Student s;
    int id;
    bool found = false;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    cout << "\nEnter Student ID to delete: ";
    cin >> id;

    while (file >> s.id) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, s.name);
        file >> s.age;
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, s.department);
        file >> s.marks;
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        if (s.id == id) {
            found = true;
            continue;
        }

        temp << s.id << '\n'
             << s.name << '\n'
             << s.age << '\n'
             << s.department << '\n'
             << s.marks << '\n';
    }

    file.close();
    temp.close();

    if (found) {
        if (remove("students.txt") != 0 ||
            rename("temp.txt", "students.txt") != 0) {
            cout << "\nError saving deleted records.\n";
            return;
        }
        cout << "\nStudent deleted successfully!\n";
    } else {
        remove("temp.txt");
        cout << "\nStudent ID not found.\n";
    }
}

// Main Function
int main() {
    int choice;

    do {
        cout << "\n====================================";
        cout << "\n      STUDENT MANAGEMENT SYSTEM";
        cout << "\n====================================";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Update Student";
        cout << "\n4. Delete Student";
        cout << "\n5. Exit";
        cout << "\n====================================";
        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cout << "\nInvalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                updateStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                cout << "\nThank you for using the system!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
