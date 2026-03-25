#include "AuthSystem.h"
#include"User.h"
#include <fstream>
#include <sstream>
#include <iostream>


User* AuthSystem::Login() {
	string Username, Password;
	cout << "\t\t     * Username  : "; cin >> Username;
	cout << "\t\t     * Password  : "; cin >> Password;


	ifstream From_User("Users.txt");
	try {
		if (!From_User.is_open()) {
			throw FileOpenException("Cannot open [Users.txt] for reading!");
		}
	}
	catch (FileOpenException& e) {
		cout << "\t\t     " << e.what() << endl;
		return nullptr;
	}



	string line;
	while (getline(From_User, line)) {
		stringstream ss(line);
		string role, userN, pass, id;
		getline(ss, role, ',');
		getline(ss, userN, ',');
		getline(ss, pass, ',');

		if (userN == Username && pass == Password) {

			if (role == "Admin") {
				return new Admin(userN, pass);
			}
			else if (role == "Seller") {

				getline(ss, id, ',');
				return new Seller(userN, pass, id);
			}
			else if (role == "Buyer") {
				return new Buyer(userN, pass);
			}

		}

	}
	From_User.close();
	throw InvalidLogin("Invalid Username or Password...!");
	return nullptr;



}

void AuthSystem::Register() {
	int choice;
	string role, userN, pass, id;
	cout << "\t\t     =>Register as, " << endl; //cin >> role;
	cout << "\t\t     1) Admin" << endl;
	cout << "\t\t     2) Seller" << endl;
	cout << "\t\t     3) Buyer" << endl;
	cout << "\t\t     "; cin >> choice;
	if (choice==1) {
		role = "Admin";
	}
	else if( choice==2) {
		role = "Seller";
	}
	else if (choice==3) {
		role = "Buyer";
	}
	else {
	 cout << "\t\t     Invalid choice! Registration failed." << endl;
		return;
	}

	cout << "\t\t     * Username : "; cin >> userN;
	cout << "\t\t     * Password : "; cin >> pass;

	ofstream To_User("Users.txt", ios::app);

	try {
		if (!To_User.is_open()) {
			throw FileOpenException("Cannot open [Users.txt] for writing!");

		}
	}
	catch (FileOpenException& e) {
		cout << "\t\t     " << e.what() << endl;
		return;
	}

	if (role == "Buyer") {
		To_User << "Buyer," << userN << "," << pass << "\n";
		cout << "\t\t     " << userN << " register (as a Buyer) successfully...!" << endl;

	}
	else if (role == "Seller") {
		cout << "\t\t     * Seller ID : "; cin >> id;
		To_User << "Seller," << userN << "," << pass << "," << id << "\n";
		cout << "\t\t     " << userN << " register (as a Seller) successfully...!" << endl;
	}
	else if (role == "Admin") {
		To_User << "Admin," << userN << "," << pass << "\n";
		cout << "\t\t     " << userN << " registered (as an Admin) successfully...!" << endl;
	}
	if (role != "Buyer" && role != "Seller" && role !="Admin") {
		cout << "\t\t     Invalid role! Registration failed." << endl;
		return;
	}


	To_User.close();

}