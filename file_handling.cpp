#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <cstdlib>
using namespace std;

#include "user management.cpp"
//File handling

void saveUsers(int count) {
    ofstream out("users.txt");
    out << count << "\n";
    for (int i = 0; i < count; i++) {
        out << ids[i] << "\n" << names[i] << "\n" << passwords[i] << "\n";
        out << offeredCount[i] << "\n";
        for (int j = 0; j < offeredCount[i]; j++) out << offered[i][j] << "\n";
        out << wantedCount[i] << "\n";
        for (int j = 0; j < wantedCount[i]; j++) out << wanted[i][j] << "\n";
    }
}

 
void loadUsers(int &count) {
    count = 0;
    ifstream in("users.txt");
    if (!in) return;                      
    string line;
    getline(in, line);
    int n = atoi(line.c_str());
    for (int i = 0; i < n && i < MAX_USERS; i++) {
        getline(in, line);  ids[i] = atoi(line.c_str());
        getline(in, names[i]);
        getline(in, passwords[i]);
        getline(in, line);  offeredCount[i] = atoi(line.c_str());
        for (int j = 0; j < offeredCount[i]; j++) getline(in, offered[i][j]);
        getline(in, line);  wantedCount[i] = atoi(line.c_str());
        for (int j = 0; j < wantedCount[i]; j++) getline(in, wanted[i][j]);
        count++;
    }
}


void saveMatch(int idA, int idB) {
    ofstream out("matches.txt", ios::app);
    out << idA << " " << idB << "\n";
}


bool alreadyMatched(int idA, int idB) {
    ifstream in("matches.txt");
    int a, b;
    while (in >> a >> b) {
        if ((a == idA && b == idB) || (a == idB && b == idA)) return true;
    }
    return false;
}


int countMyMatches(int myId) {
    ifstream in("matches.txt");
    int a, b, total = 0;
    while (in >> a >> b)
        if (a == myId || b == myId) total++;
    return total;
}


//Features

void inputSkills(string arr[], int *count, string label) {
    cout << "\nEnter " << label << " (max " << MAX_SKILLS << ", type 'done' to finish)\n";
    while (*count < MAX_SKILLS) {
        string skill = toLower(readLine("  Skill " + to_string(*count + 1) + ": "));
        if (skill == "done") {
            if (*count == 0) cout << "  Please enter at least one skill.\n";
            else return;
        }
        else if (skill.empty())
            cout << "  Skill cannot be empty.\n";
        else if (searchSkill(arr, *count, skill, 0))
            cout << "  You already added that skill.\n";
        else {
            arr[*count] = skill;
            (*count)++;
        }
    }
    cout << "  Maximum reached.\n";
}


void addOneSkill(string arr[], int *count) {
    if (*count >= MAX_SKILLS) {
        cout << "That list is full.\n";
        return;
    }
    string s = toLower(readLine("New skill: "));
    if (s.empty() || searchSkill(arr, *count, s, 0))
        cout << "Skill empty or already added.\n";
    else {
        arr[*count] = s;
        (*count)++;
        cout << "Added.\n";
    }
}

void showProfile(int me) {
    cout << "\n--- Your Profile ---\n";
    cout << "ID: " << ids[me] << "   Username: " << names[me] << "\n";
    cout << "Can teach     : ";
    for (int i = 0; i < offeredCount[me]; i++) {
        cout << offered[me][i];
        if (i + 1 < offeredCount[me]) cout << ", ";
    }
    cout << "\nWants to learn: ";
    for (int i = 0; i < wantedCount[me]; i++) {
        cout << wanted[me][i];
        if (i + 1 < wantedCount[me]) cout << ", ";
    }
    cout << "\n";
}

void printMatchDetail(int me, int other) {
    cout << "   Partner: " << names[other] << "  (ID " << ids[other]
         << ", match score " << mutualScore(me, other) << ")\n";
    cout << "   They can teach you : ";
    printCommon(wanted[me], wantedCount[me], offered[other], offeredCount[other]);
    cout << "\n   You can teach them : ";
    printCommon(wanted[other], wantedCount[other], offered[me], offeredCount[me]);
    cout << "\n";
}

int autoMatch(int me, int count) {
    int candIndex[MAX_USERS];
    int candScore[MAX_USERS];
    int c = 0;
    for (int i = 0; i < count; i++) {
        if (i == me) continue;                     
        int score = mutualScore(me, i);
        if (score > 0 && !alreadyMatched(ids[me], ids[i])) {
            candIndex[c] = i;
            candScore[c] = score;
            c++;
        }
    }
    if (c == 0) return 0;

    sortMatches(candIndex, candScore, c);                 
    cout << "\n*** " << c << " NEW MATCH(ES) FOUND AUTOMATICALLY! ***\n";
    for (int k = 0; k < c; k++) {
        saveMatch(ids[me], ids[candIndex[k]]);
        cout << "\nMatch #" << (k + 1) << "\n";
        printMatchDetail(me, candIndex[k]);
    }
    return c;
}

void registerUser(int &count) {
    if (count >= MAX_USERS) {
        cout << "Sorry, the app is full.\n";
        return;
    }
    cout << "\n--- Create your SkillSwap ID ---\n";
    string name = readLine("Choose a username: ");
    if (name.empty()) {
        cout << "Username cannot be empty.\n";
        return;
    }
    if (usernameExists(count, name)) {
        cout << "That username is taken.\n";
        return;
    }
    string pass = readLine("Choose a password: ");
    if (pass.size() < 4) {
        cout << "Password must be at least 4 characters.\n";
        return;
    }

    int u = count;                       // the new user's slot
    ids[u] = count + 1;                 
    names[u] = name;
    passwords[u] = pass;
    offeredCount[u] = 0;
    wantedCount[u] = 0;
    inputSkills(offered[u], &offeredCount[u], "skills you CAN TEACH");
    inputSkills(wanted[u], &wantedCount[u], "skills you WANT TO LEARN");
    count++;
    saveUsers(count);
    cout << "\nWelcome, " << names[u] << "! Your SkillSwap ID is " << ids[u] << ".\n";
    if (autoMatch(u, count) == 0)
        cout << "\nNo match yet. SkillSwap will match you automatically as soon as a suitable student joins.\n";
}

// returns the position of the logged-in user, or -1 if login failed
int loginUser(int count) {
    cout << "\n--- Login ---\n";
    string name = readLine("Username: ");
    for (int attempt = 1; attempt <= 3; attempt++) {         // 3 attempts
        string pass = readLine("Password: ");
        for (int i = 0; i < count; i++) {
            if (toLower(names[i]) == toLower(name) && passwords[i] == pass)
                return i;
        }
        cout << "Wrong username or password (" << attempt << "/3)\n";
    }
    return -1;
}

void viewMyMatches(int me, int count) {
    ifstream in("matches.txt");
    cout << "\n--- Your Matches ---\n";
    int a, b, found = 0;
    while (in >> a >> b) {
        int otherId = -1;
        if (a == ids[me]) otherId = b;
        else if (b == ids[me]) otherId = a;
        if (otherId == -1) continue;
        int other = findUserById(count, otherId);
        if (other != -1) {
            found++;
            cout << "\nMatch #" << found << "\n";
            printMatchDetail(me, other);
        }
    }
    if (found == 0) cout << "No matches yet.\n";
}

void updateSkills(int me, int count) {
    cout << "\n1. Add a skill I can teach\n2. Add a skill I want to learn\n";
    int c = readInt("Choose: ");
    switch (c) {
        case 1:
            addOneSkill(offered[me], &offeredCount[me]);
            break;
        case 2:
            addOneSkill(wanted[me], &wantedCount[me]);
            break;
        default:
            cout << "Invalid choice.\n";
    }
    saveUsers(count);
}

void userMenu(int me, int count) {
   
    int newOnes = autoMatch(me, count);
    int total = countMyMatches(ids[me]);
    if (newOnes == 0 && total > 0)
        cout << "\nYou have " << total << " match(es). Choose option 2 to see them.\n";
    else if (total == 0)
        cout << "\nNo matches yet. SkillSwap will match you automatically when a suitable student joins.\n";

    int choice;
    do {
        cout << "\n===== Hello, " << names[me] << " =====\n"
             << "1. View my profile\n"
             << "2. View my matches\n"
             << "3. Update my skills (re-matches automatically)\n"
             << "4. Logout\n";
        choice = readInt("Choose: ");
        switch (choice) {
            case 1: showProfile(me); break;
            case 2: viewMyMatches(me, count); break;
            case 3:
                updateSkills(me, count);
                autoMatch(me, count);
                break;
            case 4: cout << "Logged out.\n"; break;
            default: cout << "Invalid choice, try again.\n";
        }
    } while (choice != 4);
}


void changeByValue(int x)    { x = x + 10; }
void changeByRef(int &x)     { x = x + 10; }
void changeByPointer(int *x) { *x = *x + 10; }

void demoPassing() {
    int n = 5;
    cout << "\n--- Pass by value / reference / pointer demo ---\n";
    cout << "Start: n = " << n << "\n";
    changeByValue(n);
    cout << "After pass by value    : n = " << n << "  (unchanged, a copy was used)\n";
    changeByRef(n);
    cout << "After pass by reference: n = " << n << "  (changed)\n";
    changeByPointer(&n);
    cout << "After pass by pointer  : n = " << n << "  (changed again)\n";
}
