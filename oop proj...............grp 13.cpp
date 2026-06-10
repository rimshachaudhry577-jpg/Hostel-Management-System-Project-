#include <iostream>
using namespace std;

// Person Class --------------------
class Person {
protected:
    string name;
    int id;
    string phone;

public:
    Person() {
        name = "";
        id = 0;
        phone = "";
    }

    Person(string n, int i, string p) {
        name = n;
        id = i;
        phone = p;
    }

    virtual void displayRole() {
        cout << "Role: Person"<<endl;
    }

    virtual ~Person() {}
};

// Complaint Class --------------------
class Complaint {
private:
    int complaintID;
    string type;
    string description;
    string status;
    string studentName;
    int roomNo;

public:
    Complaint() {
        complaintID = 0;
        type = "";
        description = "";
        status = "Pending";
        studentName = "";
        roomNo = 0;
    }

    Complaint(int id, string t, string d, string s, int r) {
        complaintID = id;
        type = t;
        description = d;
        studentName = s;
        roomNo = r;
        status = "Pending";
    }

    int getComplaintID() { 
	return complaintID;
	 }
    string getStatus() {
	 return status;
	  }
    string getStudentName() {
	 return studentName;
	  }

    void setStatus(string s) {
	 status = s;
	  }

    void displayComplaint() {
        cout << "\n---------------------------\n";
        cout << "Complaint ID: " << complaintID << endl;
        cout << "Student Name: " << studentName << endl;
        cout << "Room No: " << roomNo << endl;
        cout << "Type: " << type << endl;
        cout << "Description: " << description << endl;
        cout << "Status: " << status << endl;
        cout << "---------------------------\n";
    }
};

//  Student Class --------------------
class Student : public Person {
private:
    int roomNo;

public:
    Student(string n, int i, string p, int r) : Person(n, i, p) {
        roomNo = r;
    }

    void displayRole() override {
        cout << "Role: Student"<<endl;
    }

    Complaint registerComplaint(int complaintID) {
        string type, description;

        cin.ignore();

        cout << "Enter Complaint Type: ";
        getline(cin, type);

        cout << "Enter Description: ";
        getline(cin, description);

        Complaint c(complaintID, type, description, name, roomNo);

        cout << "\nComplaint Registered Successfully!"<<endl;
        cout << "Your Complaint ID is: " << complaintID << endl;

        return c;
    }
};

//  Admin Class --------------------
class Admin : public Person {
public:
    Admin(string n, int i, string p) : Person(n, i, p) {}

    void displayRole() override {
        cout << "Role: Admin"<<endl;
    }

    void viewAllComplaints(Complaint complaints[], int count) {
        if (count == 0) {
            cout << "\nNo complaints found."<<endl;
            return;
        }

        for (int i = 0; i < count; i++) {
            complaints[i].displayComplaint();
        }
    }

    void searchComplaint(Complaint complaints[], int count) {
        int id;
        cout << "Enter Complaint ID: ";
        cin >> id;

        for (int i = 0; i < count; i++) {
            if (complaints[i].getComplaintID() == id) {
                complaints[i].displayComplaint();
                return;
            }
        }

        cout << "Complaint not found."<<endl;
    }

    void viewPendingComplaints(Complaint complaints[], int count) {
        bool found = false;

        for (int i = 0; i < count; i++) {
            if (complaints[i].getStatus() == "Pending") {
                complaints[i].displayComplaint();
                found = true;
            }
        }

        if (!found)
            cout << "No pending complaints."<<endl;
    }

    void deleteComplaint(Complaint complaints[], int &count) {
        int id;
        cout << "Enter Complaint ID to Delete: ";
        cin >> id;

        for (int i = 0; i < count; i++) {
            if (complaints[i].getComplaintID() == id) {

                for (int j = i; j < count - 1; j++) {
                    complaints[j] = complaints[j + 1];
                }

                count--;
                cout << "Complaint Deleted Successfully."<<endl;
                return;
            }
        }

        cout << "Complaint not found."<<endl;
    }

    
};

// Main --------------------
int main() {

    Complaint complaints[100];
    int complaintCount = 0;
    int nextComplaintID = 1001;

    int choice;

    do {
        cout << "\n====================================\n";
        cout << " HOSTEL COMPLAINT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Student Panel"<<endl;
        cout << "2. Admin Panel"<<endl;
        cout << "3. Exit"<<endl;
        cout << "Enter Choice: ";
        cin >> choice;

//  Student Panel ----------------
        if (choice == 1) {

            string name, phone;
            int id, roomNo;

            cin.ignore();

            cout << "Enter Student Name: ";
            getline(cin, name);

            cout << "Enter Student ID: ";
            cin >> id;

            cin.ignore();

            cout << "Enter Phone: ";
            getline(cin, phone);

            cout << "Enter Room No: ";
            cin >> roomNo;

            Student s(name, id, phone, roomNo);

            int studentChoice;

            do {
                cout << "\n----- STUDENT MENU -----"<<endl;
                cout << "1. Register Complaint"<<endl;
                cout << "2. Back"<<endl;
                cout << "Enter Choice: ";
                cin >> studentChoice;

                if (studentChoice == 1) {
                    complaints[complaintCount] =
                        s.registerComplaint(nextComplaintID);

                    complaintCount++;
                    nextComplaintID++;
                }

            } while (studentChoice != 2);
        }

//  Admin Panel ----------------
        else if (choice == 2) {

            Admin a("Admin", 1, "0000"); 

            int adminChoice;

            do {
                cout << "\n----- ADMIN MENU -----\n";
                cout << "1. View All Complaints"<<endl;
                cout << "2. Search Complaint"<<endl;
                cout << "3. View Pending Complaints"<<endl;
                cout << "4. Delete Complaint"<<endl;
                cout << "6. Back"<<endl;
                cout << "Enter Choice: ";
                cin >> adminChoice;

                if (adminChoice == 1)
                    a.viewAllComplaints(complaints, complaintCount);

                else if (adminChoice == 2)
                    a.searchComplaint(complaints, complaintCount);

                else if (adminChoice == 3)
                    a.viewPendingComplaints(complaints, complaintCount);

                else if (adminChoice == 4)
                    a.deleteComplaint(complaints, complaintCount);

            } while (adminChoice != 6);
        }

    } while (choice != 3);

    cout << "Thank you for using the system."<<endl;
    return 0;
}