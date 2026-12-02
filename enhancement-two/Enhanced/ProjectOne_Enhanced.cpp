/* CS 499 Milestone Three - Algorithms and Data Structures
 * Enhanced from CS 410 ProjectTwo / ProjectOne.cpp (October 14, 2026).
 * Enhancement Date: November 20, 2026
 * Demonstrates Customer struct, unordered_map lookup, and alphabetical sorting.
 * Academic demonstration only: original authentication is not production secure.
 */
#include <algorithm>
#include <iostream>
#include <limits>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

struct Customer {
    int id;
    string name;
    int service;
};

using CustomerTable = unordered_map<int, Customer>;

CustomerTable createCustomers() {
    return {
        {1, {1, "Bob Jones", 1}},
        {2, {2, "Sarah Davis", 2}},
        {3, {3, "Amy Friendly", 1}},
        {4, {4, "Johnny Smith", 1}},
        {5, {5, "Carol Spears", 2}}
    };
}

bool readInt(const string& prompt, int& value) {
    cout << prompt << endl;
    if (!(cin >> value)) {
        if (cin.eof()) return false;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number." << endl;
        return false;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

bool checkUserPermissionAccess() {
    string username, password;
    cout << "Enter your username:" << endl;
    if (!(cin >> username)) return false;
    cout << "Enter your password:" << endl;
    if (!(cin >> password)) return false;
    // Original demo authentication retained; replace with real account
    // verification and securely stored password hashes in production.
    return password == "123";
}

void displayCustomers(const CustomerTable& customers, bool alphabetical) {
    vector<Customer> records;
    records.reserve(customers.size());
    for (const auto& entry : customers) records.push_back(entry.second);

    if (alphabetical) {
        sort(records.begin(), records.end(),
             [](const Customer& a, const Customer& b) {
                 if (a.name == b.name) return a.id < b.id;
                 return a.name < b.name;
             });
    } else {
        sort(records.begin(), records.end(),
             [](const Customer& a, const Customer& b) {
                 return a.id < b.id;
             });
    }

    cout << "Client's Name    Service Selected (1 = Brokerage, 2 = Retirement)" << endl;
    for (const Customer& customer : records) {
        cout << customer.id << ". " << customer.name
             << " selected option " << customer.service << endl;
    }
}

void changeCustomerChoice(CustomerTable& customers) {
    int clientId = 0;
    if (!readInt("Enter the number of the client that you wish to change", clientId)) return;

    auto found = customers.find(clientId); // average O(1) hash-table lookup
    if (found == customers.end()) {
        cout << "Invalid client number. Please select an existing client." << endl;
        return;
    }

    int newService = 0;
    if (!readInt("Please enter the client's new service choice (1 = Brokerage, 2 = Retirement)", newService)) return;
    if (newService != 1 && newService != 2) {
        cout << "Invalid service. Please enter 1 or 2." << endl;
        return;
    }

	found->second.service = newService;
    cout << "Client service updated successfully." << endl;
}

int main() {
    CustomerTable customers = createCustomers();
    const int MAX_ATTEMPTS = 3;
    bool authenticated = false;

    cout << "Created by Christopher Mooers" << endl;
    cout << "Hello! Welcome to our Investment Company" << endl;
    for (int attempt = 0; attempt < MAX_ATTEMPTS; ++attempt) {
        if (checkUserPermissionAccess()) {
            authenticated = true;
            break;
        }
        if (cin.eof()) break;
        cout << "Invalid Password. Please try again" << endl;
    }
    if (!authenticated) {
        cout << "Maximum login attempts reached or input closed. Access denied." << endl;
        return 1;
    }

    while (true) {
        cout << "What would you like to do?" << endl;
        cout << "DISPLAY the client list by ID (enter 1)" << endl;
        cout << "CHANGE a client's choice (enter 2)" << endl;
        cout << "Exit the program (enter 3)" << endl;
        cout << "DISPLAY clients alphabetically (enter 4)" << endl;

        int choice = 0;
        if (!readInt("Enter your selection:", choice)) {
            if (cin.eof()) {
                cout << "Input closed. Exiting program." << endl;
                return 1;
            }
            continue;
        }
        if (choice == 1) displayCustomers(customers, false);
        else if (choice == 2) changeCustomerChoice(customers);
        else if (choice == 3) break;
        else if (choice == 4) displayCustomers(customers, true);
        else cout << "Invalid selection. Please enter 1, 2, 3, or 4." << endl;
    }
    return 0;
}
