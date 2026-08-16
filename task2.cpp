#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool usernameExists(string username)
{
    ifstream file("users.txt");

    string savedUsername, savedPassword;

    while (file >> savedUsername >> savedPassword)
    {
        if (savedUsername == username)
        {
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

void registerUser()
{
    string username, password;

    cout << "\n--- Registration ---\n";
    cout << "Enter username: ";
    cin >> username;

    if (usernameExists(username))
    {
        cout << "Error: Username already exists.\n";
        return;
    }

    cout << "Enter password: ";
    cin >> password;

    if (username.empty() || password.empty())
    {
        cout << "Error: Username and password cannot be empty.\n";
        return;
    }

    ofstream file("users.txt", ios::app);

    if (!file)
    {
        cout << "Error: Unable to save user information.\n";
        return;
    }

    file << username << " " << password << endl;
    file.close();

    cout << "Registration successful!\n";
}

void loginUser()
{
    string username, password;
    string savedUsername, savedPassword;
    bool found = false;

    cout << "\n--- Login ---\n";
    cout << "Enter username: ";
    cin >> username;

    cout << "Enter password: ";
    cin >> password;

    ifstream file("users.txt");

    while (file >> savedUsername >> savedPassword)
    {
        if (savedUsername == username && savedPassword == password)
        {
            found = true;
            break;
        }
    }

    file.close();

    if (found)
    {
        cout << "Login successful! Welcome, " << username << ".\n";
    }
    else
    {
        cout << "Error: Invalid username or password.\n";
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== Login and Registration System =====\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            registerUser();
            break;

        case 2:
            loginUser();
            break;

        case 3:
            cout << "Program ended.\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 3);

    return 0;
}