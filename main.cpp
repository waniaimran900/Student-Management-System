#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>
#include <cctype>
using namespace std;

int main() {
string studentName;
int studentId;
int studentAge;

vector<string> names;
vector<int> ids;
vector<int> ages;

// Load saved students
ifstream inFile("students.txt");
string line;

while (getline(inFile, line)) {
if (line.empty()) {
continue;
}

string first;
stringstream ss(line);
ss >> first;

if (isdigit(first[0])) {
studentId = stoi(first);
ss >> studentAge;
ss.ignore(numeric_limits<streamsize>::max(), ' ');
getline(ss, studentName);
}
else {
studentName = first;
ss >> studentId >> studentAge;
}

ids.push_back(studentId);
ages.push_back(studentAge);
names.push_back(studentName);
}

inFile.close();

while (true) {
cout << "\n======================================" << endl;
cout << " STUDENT MANAGEMENT SYSTEM" << endl;
cout << "======================================" << endl;
cout << "Total Students: " << names.size() << endl;
cout << "--------------------------------------" << endl;
cout << "1. Add Student" << endl;
cout << "2. View Students" << endl;
cout << "3. Search Student" << endl;
cout << "4. Update Student" << endl;
cout << "5. Delete Student" << endl;
cout << "6. Exit" << endl;
cout << "======================================" << endl;

int choice;

while (true) {
cout << "Enter your choice: ";

if (cin >> choice && choice >= 1 && choice <= 6) {
break;
}

cout << "Invalid input. Please enter a number from 1 to 6." << endl;

cin.clear();
cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

if (choice == 1) {
cin.ignore(numeric_limits<streamsize>::max(), '\n');

cout << "\n--- Add Student ---" << endl;

cout << "Enter student name: ";
getline(cin, studentName);

while (studentName.empty()) {
cout << "Name cannot be empty. Enter student name: ";
getline(cin, studentName);
}

while (true) {
cout << "Enter student ID: ";

if (cin >> studentId && studentId > 0) {
break;
}

cout << "Invalid ID. Please enter a positive number." << endl;

cin.clear();
cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool duplicate = false;

for (int i = 0; i < ids.size(); i++) {
if (ids[i] == studentId) {
duplicate = true;
break;
}
}

if (duplicate) {
cout << "\nStudent ID already exists. Please use a different ID." << endl;
}
else {
while (true) {
cout << "Enter student age: ";

if (cin >> studentAge && studentAge > 0 && studentAge <= 120) {
break;
}

cout << "Invalid age. Please enter an age between 1 and 120." << endl;

cin.clear();
cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

names.push_back(studentName);
ids.push_back(studentId);
ages.push_back(studentAge);

cout << "\nStudent added successfully!" << endl;
}
}

else if (choice == 2) {
cout << "\n--- Student List ---" << endl;

if (names.empty()) {
cout << "No students saved yet." << endl;
}
else {
for (int i = 0; i < names.size(); i++) {
cout << "\nStudent " << i + 1 << endl;
cout << "--------------------" << endl;
cout << "Name : " << names[i] << endl;
cout << "ID : " << ids[i] << endl;
cout << "Age : " << ages[i] << endl;
cout << "--------------------" << endl;
}
}
}

else if (choice == 3) {
int searchId;
bool found = false;

cout << "\n--- Search Student ---" << endl;

while (true) {
cout << "Enter student ID to search: ";

if (cin >> searchId && searchId > 0) {
break;
}

cout << "Invalid ID. Please enter a positive number." << endl;

cin.clear();
cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

for (int i = 0; i < ids.size(); i++) {
if (ids[i] == searchId) {
cout << "\nStudent found!" << endl;
cout << "--------------------" << endl;
cout << "Name : " << names[i] << endl;
cout << "ID : " << ids[i] << endl;
cout << "Age : " << ages[i] << endl;
cout << "--------------------" << endl;

found = true;
break;
}
}

if (!found) {
cout << "\nStudent not found." << endl;
}
}

else if (choice == 4) {
int updateId;
bool found = false;

cout << "\n--- Update Student ---" << endl;

while (true) {
cout << "Enter student ID to update: ";

if (cin >> updateId && updateId > 0) {
break;
}

cout << "Invalid ID. Please enter a positive number." << endl;

cin.clear();
cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

for (int i = 0; i < ids.size(); i++) {
if (ids[i] == updateId) {
cin.ignore(numeric_limits<streamsize>::max(), '\n');

cout << "Enter new name: ";
getline(cin, names[i]);

while (names[i].empty()) {
cout << "Name cannot be empty. Enter new name: ";
getline(cin, names[i]);
}

while (true) {
cout << "Enter new age: ";

if (cin >> ages[i] && ages[i] > 0 && ages[i] <= 120) {
break;
}

cout << "Invalid age. Please enter an age between 1 and 120." << endl;

cin.clear();
cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

cout << "\nStudent updated successfully!" << endl;

found = true;
break;
}
}

if (!found) {
cout << "\nStudent not found." << endl;
}
}

else if (choice == 5) {
int deleteId;
bool found = false;

cout << "\n--- Delete Student ---" << endl;

while (true) {
cout << "Enter student ID to delete: ";

if (cin >> deleteId && deleteId > 0) {
break;
}

cout << "Invalid ID. Please enter a positive number." << endl;

cin.clear();
cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

for (int i = 0; i < ids.size(); i++) {
if (ids[i] == deleteId) {
names.erase(names.begin() + i);
ids.erase(ids.begin() + i);
ages.erase(ages.begin() + i);

cout << "\nStudent deleted successfully!" << endl;

found = true;
break;
}
}

if (!found) {
cout << "\nStudent not found." << endl;
}
}

else if (choice == 6) {
ofstream outFile("students.txt");

for (int i = 0; i < names.size(); i++) {
outFile << ids[i] << " "
<< ages[i] << " "
<< names[i] << endl;
}

outFile.close();

cout << "\nStudents saved successfully!" << endl;
cout << "Thank you for using the Student Management System!" << endl;
cout << "Exiting program..." << endl;

return 0;
}
}

return 0;
}