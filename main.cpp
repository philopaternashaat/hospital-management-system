#include <iostream>
#include <string>
using namespace std;

//================ PERSON ===================
class person {
private:
    int age;
    string name, address, email, phonenum;
public:
    void getpersondata() {
        cout << "Enter your name: "; cin >> name;
        cout << "Enter age: "; cin >> age;
        cout << "Enter address: "; cin >> address;
        cout << "Enter your email address: "; cin >> email;
        cout << "Enter your phone number: "; cin >> phonenum;
    }
    void showpersondata() {
        cout << "Name: " << name
             << " | Age: " << age
             << " | Address: " << address
             << " | Email: " << email
             << " | Phone: " << phonenum;
    }
    string getName() { return name; }
};

//================ DISEASE ===================
class disease {
private:
    string diseasename;
public:
    void getdiseasedata() {
        cout << "Enter specialization: "; cin >> diseasename;
    }
    void showdiseasename() { cout << diseasename; }
    string getDisease() { return diseasename; }
};

//================ AVAILABILITY ===================
class availability {
private:
    string days[7];
    int countDays;
public:
    availability() { countDays = 0; }
    void getavailabilitydata() {
        cout << "How many days are you available? "; cin >> countDays;
        if (countDays < 0) countDays = 0;
        if (countDays > 7) countDays = 7;
        cout << "Enter days: ";
        for (int i = 0; i < countDays; i++) cin >> days[i];
    }
    void displayavailabilitydata() {
        for (int i = 0; i < countDays; i++) {
            cout << days[i];
            if (i < countDays - 1) cout << ", ";
        }
    }
};

//================ DOCTOR ===================
class doctor : public person {
private:
    int doctorID;
    disease dis;
    availability availible;
public:
    void getdoctordata() {
        cout << "\n--- Enter Doctor Data ---" << endl;
        getpersondata();
        cout << "Enter doctor ID: "; cin >> doctorID;
        dis.getdiseasedata();
        availible.getavailabilitydata();
    }
    void showdoctordata() {
        cout << "Dr. " << getName()
             << " | Specialization: "; dis.showdiseasename();
        cout << " | Available: "; availible.displayavailabilitydata();
        cout << endl;
    }
    int getID() { return doctorID; }
};

//================ NODE for DOCTOR LIST ===================
class Node {
public:
    doctor data;
    Node* next;
    Node* prev;
    Node(doctor d) { data = d; next = NULL; prev = NULL; }
};

//================ DOCTOR LIST ===================
class doctorlist {
private:
    Node* head;
    Node* tail;
public:
    doctorlist() { head = tail = NULL; }

    void insertdoctor(doctor d) {
        Node* newnode = new Node(d);
        if (!head) { head = tail = newnode; }
        else { newnode->next = head; head->prev = newnode; head = newnode; }
        cout << "Doctor added successfully!\n";
    }

    void deleteFromBeginning() {
        if (!head) { cout << "List empty\n"; return; }
        Node* temp = head;
        if (head == tail) head = tail = NULL;
        else { head = head->next; head->prev = NULL; }
        delete temp;
        cout << "Deleted doctor from beginning.\n";
    }

    void deleteFromEnd() {
        if (!tail) { cout << "List empty\n"; return; }
        Node* temp = tail;
        if (head == tail) head = tail = NULL;
        else { tail = tail->prev; tail->next = NULL; }
        delete temp;
        cout << "Deleted doctor from end.\n";
    }

    void deleteByID(int id) {
        if (!head) { cout << "List empty\n"; return; }
        Node* temp = head;
        while (temp) {
            if (temp->data.getID() == id) {
                if (temp == head) { deleteFromBeginning(); return; }
                else if (temp == tail) { deleteFromEnd(); return; }
                else {
                    temp->prev->next = temp->next;
                    temp->next->prev = temp->prev;
                    delete temp;
                    cout << "Deleted doctor with ID " << id << " from middle.\n";
                    return;
                }
            }
            temp = temp->next;
        }
        cout << "Doctor with ID " << id << " not found.\n";
    }

    void searchByID(int id) {
        if (!head) { cout << "List empty\n"; return; }
        Node* temp = head;
        while (temp) {
            if (temp->data.getID() == id) {
                cout << "Doctor found: ";
                temp->data.showdoctordata();
                return;
            }
            temp = temp->next;
        }
        cout << "Doctor with ID " << id << " not found.\n";
    }
};

//================ PATIENT QUEUE ===================
struct Patient {
    int id;
    string name;
    int severity;
};

struct NodeP {
    Patient data;
    NodeP* next;
};

class PatientQueue {
private:
    NodeP* frontPtr;
    NodeP* backPtr;
public:
    PatientQueue() { frontPtr = backPtr = NULL; }
    bool isEmpty() { return frontPtr == NULL; }

    void enqueue(Patient p) {
        NodeP* newNode = new NodeP{p, NULL};
        if (isEmpty()) frontPtr = backPtr = newNode;
        else { backPtr->next = newNode; backPtr = newNode; }
        cout << "Patient added successfully!\n";
    }

    void dequeue() {
        if (isEmpty()) { cout << "Queue is empty!\n"; return; }
        NodeP* temp = frontPtr;
        frontPtr = frontPtr->next;
        cout << "Patient removed: " << temp->data.name << endl;
        delete temp;
        if (frontPtr == NULL) backPtr = NULL;
    }

    void front() {
        if (!isEmpty()) cout << "Front Patient: " << frontPtr->data.name
                             << " (ID: " << frontPtr->data.id << ")\n";
        else cout << "Queue empty\n";
    }

    void back() {
        if (!isEmpty()) cout << "Back Patient: " << backPtr->data.name
                             << " (ID: " << backPtr->data.id << ")\n";
        else cout << "Queue empty\n";
    }

    void clear() {
        while (!isEmpty()) dequeue();
        cout << "Queue cleared.\n";
    }
};

//================ MAIN ===================
int main() {
    doctorlist dlist;
    PatientQueue pq;
    int choice;
    do {
        cout << "\n=== Hospital System Menu ===\n";
        cout << "1. Add Doctor\n";
        cout << "2. Search Doctor by ID\n";
        cout << "3. Delete Doctor from Beginning\n";
        cout << "4. Delete Doctor from End\n";
        cout << "5. Delete Doctor by ID\n";
        cout << "6. Add Patient to Queue\n";
        cout << "7. Remove Patient from Queue\n";
        cout << "8. Show Front Patient\n";
        cout << "9. Show Back Patient\n";
        cout << "10. Clear Patient Queue\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                doctor d;
                d.getdoctordata();
                dlist.insertdoctor(d);
                break;
            }
            case 2: {
                int id;
                cout << "Enter Doctor ID to search: "; cin >> id;
                dlist.searchByID(id);
                break;
            }
            case 3: dlist.deleteFromBeginning(); break;
            case 4: dlist.deleteFromEnd(); break;
            case 5: {
                int id;
                cout << "Enter Doctor ID to delete: "; cin >> id;
                dlist.deleteByID(id);
                break;
            }
            case 6: {
                Patient p;
                cout << "Enter Patient ID: "; cin >> p.id;
                cout << "Enter Patient Name: "; cin >> p.name;
                cout << "Enter Patient Severity: "; cin >> p.severity;
                pq.enqueue(p);
                break;
            }
            case 7: pq.dequeue(); break;
            case 8: pq.front(); break;
            case 9: pq.back(); break;
            case 10: pq.clear(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);
    return 0;
}
