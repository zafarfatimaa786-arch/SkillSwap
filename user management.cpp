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
// PASS BY POINTER
void swapInts(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// PASS BY REFERENCE
void swapRef(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

//  2. RECURSION AND FUNCTION WITH ARRAYS 



bool searchSkill(string arr[], int n, string skill, int index) {
    if (index >= n) return false;                    // base case: not found
    if (arr[index] == skill) return true;            // base case: found
    return searchSkill(arr, n, skill, index + 1);    // recursive call
}


int countCommon(string want[], int wn, string offer[], int on, int idx) {
    if (idx >= wn) return 0;                         // base case
    int found = 0;
    if (searchSkill(offer, on, want[idx], 0)) found = 1;
    return found + countCommon(want, wn, offer, on, idx + 1);
}


void sortMatches(int index[], int score[], int n) {
    if (n <= 1) return;                              // base case
    for (int i = 0; i < n - 1; i++) {
        if (score[i] < score[i + 1]) {
            swapInts(&score[i], &score[i + 1]);      // pointers
            swapRef(index[i], index[i + 1]);         // references
        }
    }
    sortMatches(index, score, n - 1);                
}


//  3. Matching helpers



int mutualScore(int a, int b) {
    int aLearnsFromB = countCommon(wanted[a], wantedCount[a], offered[b], offeredCount[b], 0);
    int bLearnsFromA = countCommon(wanted[b], wantedCount[b], offered[a], offeredCount[a], 0);
    if (aLearnsFromB > 0 && bLearnsFromA > 0)
        return aLearnsFromB + bLearnsFromA;
    return 0;
}


void printCommon(string want[], int wn, string offer[], int on) {
    bool first = true;
    for (int i = 0; i < wn; i++) {
        if (searchSkill(offer, on, want[i], 0)) {
            if (!first) cout << ", ";
            cout << want[i];
            first = false;
        }
    }
}


int findUserById(int count, int id) {
    for (int i = 0; i < count; i++)
        if (ids[i] == id) return i;
    return -1;
}

bool usernameExists(int count, string name) {
    for (int i = 0; i < count; i++)
        if (toLower(names[i]) == toLower(name)) return true;
    return false;
}
