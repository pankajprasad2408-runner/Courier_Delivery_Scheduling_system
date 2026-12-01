#include <iostream>
#include <string>
#include <queue>
#include <vector>
using namespace std;

class Courier {

public:

    int trackingID;
    string customerName;
    string address;
    string deliveryType;
    int priority;
    string status;

};

struct ComparePriority {

    bool operator()(const Courier& a, const Courier& b) const {

        return a.priority > b.priority;

    }

};

struct Node {

    Courier data;
    Node* next;

};

class CourierList {

private:

    Node* head;

public:

    CourierList() {
        head = NULL;
    }

    void insertCourier(Courier c) {

        Node* newNode = new Node;

        newNode->data = c;
        newNode->next = NULL;

        if (head == NULL) {

            head = newNode;

        }

        else {

            Node* temp = head;

            while (temp->next != NULL) {
                temp = temp->next;
            }

            temp->next = newNode;

        }

        cout << "\nCourier Record Saved!";
    }

    void displayAll() {

        Node* temp = head;

        if (head == NULL) {
            cout << "\nNo Records Found!";
            return;
        }

        while (temp != NULL) {

            cout << "\nTracking ID: "
                 << temp->data.trackingID;

            cout << "\nCustomer: "
                 << temp->data.customerName;

            cout << "\nAddress: "
                 << temp->data.address;

            cout << "\nDelivery Type: "
                 << temp->data.deliveryType;

            cout << "\nStatus: "
                 << temp->data.status;

            cout << "\n-------------------";

            temp = temp->next;
        }
    }

    void searchCourier(int id) {

        Node* temp = head;

        while (temp != NULL) {

            if (temp->data.trackingID == id) {

                cout << "\nCourier Found!";
                cout << "\nCustomer: "
                     << temp->data.customerName;

                cout << "\nStatus: "
                     << temp->data.status;

                return;
            }

            temp = temp->next;
        }

        cout << "\nCourier Not Found!";
    }

    void updateStatus(int id, string newStatus) {

        Node* temp = head;

        while (temp != NULL) {

            if (temp->data.trackingID == id) {

                temp->data.status = newStatus;

                cout << "\nStatus Updated!";
                return;
            }

            temp = temp->next;
        }

        cout << "\nCourier Not Found!";
    }

    ~CourierList() {

        Node* temp;

        while (head != NULL) {

            temp = head;
            head = head->next;

            delete temp;
        }

    }

};
  

priority_queue<
    Courier,
    vector<Courier>,
    ComparePriority
> expressQueue;

void addCourier() {

    Courier c;

    cout << "\nEnter Tracking ID: ";
    cin >> c.trackingID;

    cin.ignore();

    cout << "Enter Customer Name: ";
    getline(cin, c.customerName);

    cout << "Enter Address: ";
    getline(cin, c.address);

    cout << "Enter Delivery Type (Normal/Express): ";
    cin >> c.deliveryType;

    cout << "Enter Priority (1-High, 2-Medium, 3-Low): ";
    cin >> c.priority;

    c.status = "Pending";

    cout << "\nCourier Added Successfully!\n";

    cout << "\n----- Courier Details -----\n";
    cout << "Tracking ID: " << c.trackingID << endl;
    cout << "Customer: " << c.customerName << endl;
    cout << "Address: " << c.address << endl;
    cout << "Delivery Type: " << c.deliveryType << endl;
    cout << "Priority: " << c.priority << endl;
    cout << "Status: " << c.status << endl;

}

queue<Courier> normalQueue;
void addNormalCourier() {

    Courier c;

    cout << "\nEnter Tracking ID: ";
    cin >> c.trackingID;

    cin.ignore();

    cout << "Enter Customer Name: ";
    getline(cin, c.customerName);

    cout << "Enter Address: ";
    getline(cin, c.address);

    c.deliveryType = "Normal";
    c.priority = 3;
    c.status = "Pending";

    normalQueue.push(c);

    cout << "\nNormal Courier Added Successfully!\n";
}
void displayQueue() {

    if (normalQueue.empty()) {
        cout << "\nNo pending couriers!\n";
        return;
    }

    queue<Courier> temp = normalQueue;

    cout << "\n--- Pending Couriers ---\n";

    while (!temp.empty()) {

        Courier c = temp.front();

        cout << "\nTracking ID: " << c.trackingID;
        cout << "\nCustomer: " << c.customerName;
        cout << "\nAddress: " << c.address;

        temp.pop();
    }
}
void scheduleDelivery() {

    if (normalQueue.empty()) {
        cout << "\nNo couriers available!\n";
        return;
    }

    Courier c = normalQueue.front();

    cout << "\nDelivering Courier...\n";
    cout << "Tracking ID: " << c.trackingID;
    cout << "\nCustomer: " << c.customerName;

    normalQueue.pop();

    cout << "\nDelivery Scheduled Successfully!\n";
}

void addExpressCourier() {

    Courier c;

    cout << "\nEnter Tracking ID: ";
    cin >> c.trackingID;

    cin.ignore();

    cout << "Enter Customer Name: ";
    getline(cin, c.customerName);

    cout << "Enter Address: ";
    getline(cin, c.address);

    c.deliveryType = "Express";

    cout << "\nSelect Priority:";
    cout << "\n1. High";
    cout << "\n2. Medium";
    cout << "\n3. Low";

    cout << "\nEnter Priority: ";
    cin >> c.priority;

    if (c.priority < 1 || c.priority > 3) {
        cout << "\nInvalid Priority!";
        return;
    }

    c.status = "Pending";

    expressQueue.push(c);

    cout << "\nExpress Courier Added Successfully!";
}

void displayExpressQueue() {

    if (expressQueue.empty()) {
        cout << "\nNo Express Couriers!";
        return;
    }

    auto temp = expressQueue;

    cout << "\n--- Express Courier List ---\n";

    while (!temp.empty()) {

        Courier c = temp.top();

        cout << "\nTracking ID: " << c.trackingID;
        cout << "\nCustomer: " << c.customerName;
        cout << "\nPriority: " << c.priority;
        cout << "\nStatus: " << c.status << endl;

        temp.pop();
    }
}

void scheduleExpressDelivery() {

    if (expressQueue.empty()) {
        cout << "\nNo Express Couriers Available!";
        return;
    }

    Courier c = expressQueue.top();

    cout << "\n--- Express Delivery ---";

    cout << "\nTracking ID: " << c.trackingID;
    cout << "\nCustomer: " << c.customerName;
    cout << "\nPriority: " << c.priority;

    expressQueue.pop();

    cout << "\nExpress Delivery Scheduled!";
}

int main() {

    int choice;

    do {

        cout << "\n1. Add Normal Courier";
        cout << "\n2. Display Normal Couriers";
        cout << "\n3. Schedule Normal Delivery";
        cout << "\n4. Add Express Courier";
        cout << "\n5. Display Express Couriers";
        cout << "\n6. Schedule Express Delivery";
        cout << "\n7. Exit";

        cout << "\n\nEnter Choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                addNormalCourier();
                break;

            case 2:
                displayQueue();
                break;

            case 3:
                scheduleDelivery();
                break;

            case 4:
                addExpressCourier();
                break;

            case 5:
                displayExpressQueue();
                break;

            case 6:
                scheduleExpressDelivery();
                break;

            case 7:
                cout << "\nThank You!";
                break;
        }

    } while (choice != 7);

    return 0;
}
