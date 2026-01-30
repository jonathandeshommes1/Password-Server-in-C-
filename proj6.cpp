#include <iostream>
#include <list>
#include <string>
#include "hashtable.h"
#include "passserver.h"

using namespace std;
using namespace cop4530;

const int MAXCHARSIZE = 256;                       // Buffer size

void PrintMenu();                                  // Print menu options
char validCheck(char);                             // Validate input
char Validate();                                   // Get and validate input

int main() {
    PassServer table(3);                           // Initialize PassServer
    pair<string, string> pair;                     // For username-password pairs
    string usern;                                  // Username
    string pass;                                   // Password

    cout << "- - - - - - - - - - - - - - - - - -" << endl << endl;
    cout << "WELCOME TO MY PASSWORD SERVER !!!  |" << endl;
    cout << "- - - - - - - - - - - - - - - - - -" << endl;

    char i;
    PrintMenu();                                   // Show menu
    i = Validate();                               // Get user choice
    
    while (i != 'x') {                            // Main loop
        string usern;
        string oldpass;
        string pass;
        string fname;
        string inputstring;

        switch (i) {
            case 'l':                             // Load from file
                cout << "Load From File selected" << endl;
                cout << "Enter filename.txt : ";
                cin >> fname;                       // Get filename
                table.load(fname.c_str());         // Load data
                break;
            case 'a':                             // Add a user
                cout << "Add User selected" << endl;
                cout << "Enter username : ";
                cin >> usern;                      // Get username
                cout << "Enter password: ";
                cin >> pass;                       // Get password
                pair.first = usern;                // Set username
                pair.second = pass;                // Set password
                table.addUser(pair);               // Add user
                break;
            case 'r':                             // Remove a user
                cout << "Remove User selected" << endl;
                cout << "Enter username : ";
                cin >> usern;                      // Get username
                table.removeUser(usern);           // Remove user
                break;
            case 'c':                             // Change user password
                cout << "Change User Password selected" << endl;
                cout << "Enter username: ";
                cin >> usern;                      // Get username
                if (!table.find(usern))            // Check existence
                    break;
                cout << "Enter old password: ";
                cin >> oldpass;                    // Get old password
                pair.first = usern;                // Set username
                pair.second = oldpass;            // Set old password
                cout << "Enter new password: ";
                cin >> pass;                       // Get new password
                table.changePassword(pair, pass); // Change password
                break;
            case 'f':                             // Find a user
                cout << "Find User selected" << endl;
                cout << "Enter username: ";
                cin >> usern;                      // Get username
                if (table.find(usern))             // Check existence
                    cout << "User found." << endl;
                else 
                    cout << "User not found." << endl;
                break;
            case 'p':                             // Display decoded password
                cout << "Display Decoded Password selected" << endl;
                cout << "Enter username: ";
                cin >> usern;                      // Get username
                if (!table.find(usern)) {          // Check existence
                    cout << "No user found with username " << usern << endl;
                    break;
                }
                inputstring = table.getpassword(usern); // Get password
                cout << "Password: " << table.decodepw(inputstring) << endl; // Decode and display
                break;
            case 'd':                             // Dump hash table
                cout << "Dump HashTable selected" << endl;
                table.dump();                     // Dump data
                break;
            case 's':                             // Display hash table size
                cout << "HashTable Size selected" << endl;
                cout << "The size is: " << table.cells() << endl; // Display size
                break;
            case 'w':                             // Write to file
                cout << "Write to Password File selected" << endl;
                cout << "Enter filename.txt : ";
                cin >> fname;                      // Get filename
                table.write_to_file(fname.c_str()); // Write data
                break;
            default:
                break;
        }
        PrintMenu();                               // Show menu
        i = Validate();                           // Get user choice
    }

    cout << "Exiting program..." << endl;
    return 0;
}

void PrintMenu() {
    cout << "\n\n";
    cout << "l - Load From File" << endl;
    cout << "a - Add User" << endl;
    cout << "r - Remove User" << endl;
    cout << "c - Change User Password" << endl;
    cout << "f - Find User" << endl;
    cout << "p - Display Decoded Password" << endl;
    cout << "d - Dump HashTable" << endl;
    cout << "s - HashTable Size" << endl;
    cout << "w - Write to Password File" << endl;
    cout << "x - Exit program" << endl;
    cout << "\nEnter choice: ";
}

char validCheck(char c) {
    while (!(c == 'l' || c == 'a' || c == 'r' || c == 'c' || c == 'f' || c == 'p' || c == 'd' || c == 's' || c == 'w' || c == 'x')) {
        cout << "Invalid entry!!!" << endl;
        cout << "\nEnter choice: ";
        cin >> c;   
    }
    return c;
}

char Validate() {
    char input;
    cin >> input;
    return validCheck(input);
}