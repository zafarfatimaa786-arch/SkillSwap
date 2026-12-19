#include<iostream>
using namespace std;

#include "file_handling.cpp"

int main() {
    int userCount = 0;
    loadUsers(userCount);                // read saved data from file

    cout << "====================================\n"
         << "   SkillSwap - Learn by teaching\n"
         << "   No cash. Pay with your own skill.\n"
         << "====================================\n";

    int choice;
    do {
        cout << "\n1. Register\n2. Login\n3. Pass-by demo\n4. Exit\n";
        choice = readInt("Choose: ");
        switch (choice) {
            case 1:
                registerUser(userCount);
                break;
            case 2: {
                int me = loginUser(userCount);
                if (me != -1) userMenu(me, userCount);
                else cout << "Login failed.\n";
                break;
            }
            case 3:
                demoPassing();
                break;
            case 4:
                cout << "Thanks for using SkillSwap. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice, try again.\n";
        }
    } while (choice != 4);

    return 0;
}
