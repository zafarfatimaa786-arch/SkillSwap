#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <cstdlib>
using namespace std;

const int MAX_USERS = 100;
const int MAX_SKILLS = 5;

//ARRAYS
int    ids[MAX_USERS];
string names[MAX_USERS];
string passwords[MAX_USERS];
string offered[MAX_USERS][MAX_SKILLS];   // skills each user can teach
int    offeredCount[MAX_USERS];
string wanted[MAX_USERS][MAX_SKILLS];    // skills each user wants to learn
int    wantedCount[MAX_USERS];
// FUNCTIONS
string toLower(string s) {
    for (int i = 0; i < (int)s.size(); i++)
        s[i] = tolower(s[i]);
    return s;
}

// PASS BY REFERENCE
void trim(string &s) {
    int start = 0;
    int end = s.size();
    while (start < end && isspace(s[start])) start++;
    while (end > start && isspace(s[end - 1])) end--;
    s = s.substr(start, end - start);
}

string readLine(string prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) {          
        cout << "\nGoodbye!\n";
        exit(0);
    }
    trim(s);
    return s;
}
int readInt(string prompt) {
    while (true) {
        string s = readLine(prompt);
        bool ok = !s.empty() && s.size() < 9;
        for (int i = 0; i < (int)s.size(); i++)
            if (!isdigit(s[i])) ok = false;
        if (ok) return atoi(s.c_str());
        cout << "  Please enter a valid number.\n";
    }
}
