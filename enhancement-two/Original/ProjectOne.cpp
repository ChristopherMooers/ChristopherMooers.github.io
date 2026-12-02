/*
 * ProjectOne.cpp
 *
 *  Created on: Oct 1, 2026
 *      Author: cbmoo
 */

#include <iostream>
#include <string>
#include <limits>

using namespace std;

// Global variables reconstructed from the program
string username;

int num1 = 1;
int num2 = 2;
int num3 = 1;
int num4 = 1;
int num5 = 2;

int choice = 0;
int changechoice = 0;
int newservice = 0;

// Function prototypes
int CheckUserPermissionAccess();
void DisplayInfo();
void ChangeCustomerChoice();

int CheckUserPermissionAccess() {
	string password;
	int compare = 0;

	// SECURITY VULNERABILITY 2: Username Not Verified
	// The application collects a username but never verifies
	// whether it belongs to an authorized user.
	// Anyone who knows the password can enter any username
	// and gain access to the client management system.
	cout << "Enter your username:" << endl;
	cin >> username;

	cout << "Enter your password:" << endl;
	cin >> password;

	// SECURITY VULNERABILITY 1: Hardcoded Password
	// The password "123" is stored directly in the source code.
	// An attacker could discover it through reverse engineering
	// and use it to gain unauthorized access to client information.
	compare = password.compare("123");

	if (compare == 0) {
		return 1;
	} else {
		return 2;
	}
}

void DisplayInfo() {
	cout << "Client's Name    Service Selected (1 = Brokerage, 2 = Retirement)"
			<< endl;

	cout << "1. Bob Jones selected option " << num1 << endl;

	cout << "2. Sarah Davis selected option " << num2 << endl;

	cout << "3. Amy Friendly selected option " << num3 << endl;

	cout << "4. Johnny Smith selected option " << num4 << endl;

	cout << "5. Carol Spears selected option " << num5 << endl;
}

void ChangeCustomerChoice() {
	// SECURITY VULNERABILITY 5: Missing Input Validation
	// The original application did not validate client numbers
	// or service selections, risking incorrect client records.

	// SECURITY FIX 3: Validate client and service selections
	// Only accept client numbers 1-5 and service choices 1-2.
	// Reject invalid input before modifying client information.

	cout << "Enter the number of the client that you wish to change" << endl;

	if (!(cin >> changechoice)) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid input. Please enter a number." << endl;
		return;
	}

	cin.ignore(numeric_limits<streamsize>::max(), '\n');

	if (changechoice < 1 || changechoice > 5) {
		cout << "Invalid client number. Please enter 1 through 5." << endl;
		return;
	}

	cout << "Please enter the client's new service choice "
			<< "(1 = Brokerage, 2 = Retirement)" << endl;

	if (!(cin >> newservice)) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid input. Please enter a number." << endl;
		return;
	}

	cin.ignore(numeric_limits<streamsize>::max(), '\n');

	if (newservice < 1 || newservice > 2) {
		cout << "Invalid service. Please enter 1 or 2." << endl;
		return;
	}

	if (changechoice == 1) {
		num1 = newservice;
	} else if (changechoice == 2) {
		num2 = newservice;
	} else if (changechoice == 3) {
		num3 = newservice;
	} else if (changechoice == 4) {
		num4 = newservice;
	} else if (changechoice == 5) {
		num5 = newservice;
	}

	cout << "Client service updated successfully." << endl;
}

int main() {
	int answer = 0;
	int loginAttempts = 0;
	const int MAX_ATTEMPTS = 3;

	cout << "Created by Christopher Mooers" << endl;
	cout << "Hello! Welcome to our Investment Company" << endl;

	// SECURITY VULNERABILITY 3: Unlimited Login Attempts
	// The application allows unlimited attempts to enter
	// the correct password without restricting failed logins.
	// This creates a brute-force vulnerability because an
	// attacker can repeatedly guess passwords until successful.

	// SECURITY FIX 1: Limit failed login attempts
	// Restrict authentication to three attempts per session
	// to reduce the risk of repeated password guessing.
	while (answer != 1 && loginAttempts < MAX_ATTEMPTS) {
		answer = CheckUserPermissionAccess();

		if (answer != 1) {
			loginAttempts++;
			cout << "Invalid Password. Please try again" << endl;
		}
	}

	// Terminate the session if authentication was unsuccessful.
	if (answer != 1) {
		cout << "Maximum login attempts reached. Access denied." << endl;
		return 1;
	}

	// Main menu
	while (choice != 3) {
		cout << "What would you like to do?" << endl;
		cout << "DISPLAY the client list (enter 1)" << endl;
		cout << "CHANGE a client's choice (enter 2)" << endl;
		cout << "Exit the program.. (enter 3)" << endl;

		// SECURITY VULNERABILITY 4: Missing Menu Input Validation
		// The application does not verify that the user enters
		// a valid numeric menu selection (1, 2, or 3).
		// Nonnumeric input can cause the input stream to fail,
		// potentially trapping the program in an infinite loop.
		// Invalid menu selections are also not rejected.

		// SECURITY FIX 2: Validate main menu input
		// Detect nonnumeric input and clear the input stream.
		// Reject selections outside the valid range of 1 to 3.
		if (!(cin >> choice)) {
			if (cin.eof()) {
				cout << "Input closed. Exiting program." << endl;
				return 1;
			}

			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Invalid input. Please enter a number." << endl;
			continue;
		}

		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		if (choice < 1 || choice > 3) {
			cout << "Invalid selection. Please enter 1, 2, or 3." << endl;
			continue;
		}

		cout << "You chose " << choice << endl;

		if (choice == 1) {
			DisplayInfo();
		} else if (choice == 2) {
			// SECURITY VULNERABILITY 6: Missing Authorization Check
			// Any authenticated user can modify client information.
			// The application does not verify whether the user has
			// permission to change client service selections.
			// This violates the principle of least privilege.

			// SECURITY RECOMMENDATION 4: Implement role-based authorization.
			// Before allowing this operation, a production application
			// should verify that the authenticated user has permission
			// to modify client records.
			// Full authorization requires verified user accounts and roles,
			// which are not implemented in this reconstructed application.
			ChangeCustomerChoice();
		}
	}

	return 0;
}

