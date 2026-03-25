#include <iostream>
#include "AuthSystem.h"
using namespace std;

int main() {
   

  
    User* currentUser = nullptr;
    int choice;

    do {
        // system("cls");  // Clear screen
        cout << endl;
        cout << "\t\t     *---------------------------------------------------*" << endl;
        cout << "\t\t     |----------<[E-Commerce Management System]>---------|" << endl;
        cout << "\t\t     *---------------------------------------------------*" << endl;
        cout << "\t\t     |                                                   |" << endl;
        cout << "\t\t     |  1. Login                                         |\n";
        cout << "\t\t     |  2. Register                                      |\n";
        cout << "\t\t     |  3. Exit                                          |\n";
        cout << "\t\t     |                                                   |" << endl;
        cout << "\t\t     *---------------------------------------------------*" << endl;
        cout << "\t\t        => Select Option : "; cin >> choice;
       
        cout << endl;

        switch (choice) {
        case 1:
            try {
                currentUser = AuthSystem::Login();  // Polymorphic login
                if (currentUser != nullptr) {
                    cout << endl;
                    cout << "\t\t     *---------------------------------------------------*" << endl;
                    cout << "\t\t     |--------------<[Welcome, " << currentUser->GetUserName()
                        << " (" << currentUser->GetRole() << ")]>--------------|"<<endl;
                    cout << "\t\t     *---------------------------------------------------*" << endl;
                    currentUser->DisplayMenu();  // Role-based menu
                    delete currentUser;  // Cleanup after session ends
                    currentUser = nullptr;
                }
            }
            catch (InvalidLogin& e) {
                cout << "\n\t\t" << e.what() << "\n";
            }

            break;

        case 2:
            AuthSystem::Register();

            break;

        case 3:
            cout << "\n\t\tThank you for using the E-Commerce System. Goodbye!\n";
            break;

        default:
            cout << "\n\t\tInvalid Option! Please choose 1-3.\n";
            break;
        }

    } while (choice != 3);

    return 0;
}




