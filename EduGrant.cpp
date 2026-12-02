#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <iomanip>
#include <algorithm> 
using namespace std;

const int FIELDS = 8;
const int MAX = 100;

string record[MAX][FIELDS];
int ids[MAX];                  
int ages[MAX];
double averages[MAX];
string residents[MAX];
string status[MAX];

int total = 0;
int nextId = 1001;             

// Function declarations
string checkQualification(double average, string resident);
void showApplicantDetails(int i);
void searchApplicant();
void swapApplicants(int a, int b);
void sortApplicants();
void saveToFile();
void loadFromFile();
void viewSavedApplicants();
void showReport();
void checkMyApplication(); 
bool askPassword();

int main() {

    cout << "------------------------------------------------------" << endl;
    cout << "                     EduGrant" << endl;
    cout << "------------------------------------------------------" << endl;

        // log in
    cout << "Enter your username: ";
    string username;
    getline(cin, username);                  
    while (username.empty()) {
        cout << "Username cannot be empty. Enter your username: ";
        getline(cin, username);
    }

    cout << "Enter your password: ";
    string password;
    getline(cin, password);                 
    while (password.empty()) {
        cout << "Password cannot be empty. Enter your password: ";   
        getline(cin, password);
    }
    cout << "Login successful! Welcome, " << username << "!" << endl;
   
    loadFromFile();

    int info;
    do {
        cout << "---------------------------------------------" << endl
             << "1. Apply for a grant" << endl
             << "2. Check my Application" << endl
             << "3. Search applicant" << endl
             << "4. Sort applicants" << endl
             << "5. View saved applicants" << endl
             << "6. Report" << endl
             << "7. Exit" << endl
             << "---------------------------------------------" << endl;
    
        cout << "Enter your choice: ";
        cin >> info;
        if (cin.fail()) {
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            cout << "Invalid input. Please enter a number." << endl;
            continue; 
        }

        switch (info) {

            case 1: {
                if (total >= MAX) {
                    cout << "Maximum number of records reached." << endl;
                    break;
                }

                cout << "------------------------------------------------------" << endl;
                cout << "                 Personal Information" << endl;

                cin.ignore();

                cout << "Enter your name (Surname, Firstname, Middlename): ";
                string name;
                getline(cin, name);

                cout << "Address: ";
                string address;
                getline(cin, address);

                cout << "Date of Birth: ";
                string dob;
                getline(cin, dob);

                cout << "Place of Birth: ";
                string pob;
                getline(cin, pob);

                cout << "Age: ";
                int age;
                cin >> age;

                cin.ignore();

                cout << "Contact Number: ";
                string contact;
                getline(cin, contact);

                cout << "School Name: ";
                string school;
                getline(cin, school);

                cout << "------------------------------------------------------" << endl;
                cout << "                 Academic Information" << endl;

                cout << "Grade Level: ";
                string grade;
                getline(cin, grade);

                cout << "Course/Program: ";
                string course;
                getline(cin, course);

                cout << "General Average: ";
                double average;
                cin >> average;

                cin.ignore();

                cout << "Resident of Malvar? (Yes/No): ";
                string resident;
                getline(cin, resident);

                // Store the information in the 2D array
                ids[total] = nextId;
                record[total][0] = name;
                record[total][1] = address;
                record[total][2] = dob;
                record[total][3] = pob;
                record[total][4] = contact;
                record[total][5] = school;
                record[total][6] = grade;
                record[total][7] = course;
                ages[total] = age;
                averages[total] = average;
                residents[total] = resident;
                status[total] = checkQualification(average, resident);

                if (status[total] == "Qualified") {
                    cout << "You are qualified for the grant!" << endl;
                } else {
                    cout << "You are not qualified for the grant." << endl;
                    cout << "Reason: " << status[total] << endl;
                }
                cout << "Your applicant number is: " << ids[total] << endl;

                total++;
                nextId++;
                saveToFile();
                cout << "Your application has been submitted." << endl;
                break;
            }

            case 2: {
                checkMyApplication ();
                break;
            }
            case 3: {
            if (askPassword()) {
                searchApplicant();
            }
                break;
            }
        
            case 4: {
                 if (askPassword()) {
                sortApplicants();
                 }
                break;
            }

            case 5: {
                 if (askPassword()) {
                viewSavedApplicants();
                 }
                break;
            }

            case 6: {
                 if (askPassword()) {
                showReport();
                 }
                break;
            }

            case 7: {
                cout << "Exiting the program." << endl;
                break;
            }

            default: {
                cout << "Invalid choice. Please try again." << endl;
                break;
            }
        }

    } while (info != 7);

    return 0;
}

bool askPassword(){
    string password;
    int tries = 0;

    while (tries <= 3) {
        cout << "Enter admin password:";
        cin >> password;

        if (password == "admin") {
            return true;
        }
        cout << "Wrong password." << endl;
        tries++;
    } 
    cout <<"Too many wrong attempts" <<endl;
    return false;
}
    
void checkMyApplication() {
        int number;

        cout << "Enter your applicant number:";
        cin >> number;
         if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input." << endl;
        return;
         }
        
         bool found = false;
         for (int i = 0; i < total; i++){
            if (ids[i] == number) {
              cout << "------------------------------------------------------" << endl;
            cout << "Applicant Number : " << ids[i] << endl;
            cout << "Name : " << record[i][0] << endl;
            cout << "General Average : " << averages[i] << endl;
            cout << "Qualification Status : " << status[i] << endl;
            cout << "------------------------------------------------------" << endl;
            found = true;
        }
            }
  if (!found) {
        cout << "Applicant not found." << endl;
    }
}

string checkQualification(double average, string resident) {
    if (resident == "Yes" || resident == "yes") {
        if (average >= 85) {
            return "Qualified";
        } else {
            return "Not Qualified: Average below 85";
        }
    } else {
        return "Not Qualified: Not a resident of Malvar";
    }
}

void showApplicantDetails(int i) {
    cout << "------------------------------------------------------" << endl;
    cout << "Applicant Number : " << ids[i] << endl;
    cout << "Name : " << record[i][0] << endl;
    cout << "Address : " << record[i][1] << endl;
    cout << "Date of Birth : " << record[i][2] << endl;
    cout << "Place of Birth : " << record[i][3] << endl;
    cout << "Age : " << ages[i] << endl;
    cout << "Contact Number : " << record[i][4] << endl;
    cout << "School Name : " << record[i][5] << endl;
    cout << "Grade Level : " << record[i][6] << endl;
    cout << "Course/Program : " << record[i][7] << endl;
    cout << "General Average : " << averages[i] << endl;
    cout << "Resident of Malvar? : " << residents[i] << endl;
    cout << "Qualification Status : " << status[i] << endl;
    cout << "------------------------------------------------------" << endl;
}

void searchApplicant() {
    if (total == 0) {
        cout << "No records found." << endl;
        return;
    }

    int option;
    cout << "1. Search by applicant number" << endl;
    cout << "2. Search by name" << endl;
    cout << "Enter your choice: ";
    cin >> option;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input." << endl;
        return;
    }

    bool found = false;

    switch (option) {
        case 1: {
            int number;
            cout << "Enter applicant number: ";
            cin >> number;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input." << endl;
                return;
            }

            for (int i = 0; i < total; i++) {
                if (ids[i] == number) {
                    showApplicantDetails(i);
                    found = true;
                }
            }
            break;
        }
        case 2: {
            cin.ignore();
            cout << "Enter name to search: ";
            string keyword;
            getline(cin, keyword);

            for (int i = 0; i < total; i++) {
                if (record[i][0].find(keyword) != string::npos) {
                    showApplicantDetails(i);
                    found = true;
                }
            }
            break;
        }
        default: {
            cout << "Invalid choice." << endl;
            return;
        }
    }

    if (!found) {
        cout << "Applicant not found." << endl;
    }
}

void swapApplicants(int a, int b) {
    swap(ids[a], ids[b]);
    for (int c = 0; c < FIELDS; c++) {
        swap(record[a][c], record[b][c]);
    }
    swap(ages[a], ages[b]);
    swap(averages[a], averages[b]);
    swap(residents[a], residents[b]);
    swap(status[a], status[b]);
}

void sortApplicants() {
    if (total < 2) {
        cout << "Not enough applicants to sort." << endl;
        return;
    }

    int option;
    cout << "1. Sort by General Average" << endl;
    cout << "2. Sort by Name" << endl;
    cout << "Enter your choice: ";
    cin >> option;

    if (option != 1 && option != 2) {
        cout << "Invalid choice." << endl;
        return;
    }

    for (int pass = 0; pass < total - 1; pass++) {
        for (int i = 0; i < total - pass - 1; i++) {
            bool needSwap = false;

            if (option == 1 && averages[i] < averages[i + 1]) {
                needSwap = true;
            } else if (option == 2 && record[i][0] > record[i + 1][0]) {
                needSwap = true;
            }

            if (needSwap) {
                swapApplicants(i, i + 1);
            }
        }
    }

    saveToFile();
    cout << "Sorting completed." << endl;

    cout << fixed << setprecision(2);
    cout << left << setw(15) << "Applicant No." << setw(30) << "Name"
         << setw(10) << "Average" << "Status" << endl;
    for (int i = 0; i < total; i++) {
        cout << left << setw(15) << ids[i] << setw(30) << record[i][0]
             << setw(10) << averages[i] << status[i] << endl;
    }
}

void saveToFile() {
    ofstream file("applicants.txt");

    for (int i = 0; i < total; i++) {
        file << ids[i] << endl;
        for (int c = 0; c < FIELDS; c++) {
            file << record[i][c] << endl;
        }
        file << ages[i] << endl;
        file << averages[i] << endl;
        file << residents[i] << endl;
        file << status[i] << endl;
    }

    file.close();
}

void loadFromFile() {
    ifstream file("applicants.txt");
    if (!file) {
        return;     // no saved file yet
    }

    string line;
    total = 0;
    while (total < MAX && getline(file, line)) {
        ids[total] = stoi(line);
        for (int c = 0; c < FIELDS; c++) {
            getline(file, record[total][c]);
        }
        getline(file, line);
        ages[total] = stoi(line);
        getline(file, line);
        averages[total] = stod(line);
        getline(file, residents[total]);
        getline(file, status[total]);
        if (ids[total] >= nextId) {
            nextId = ids[total] + 1;
        }
        total++;
    }

    file.close();
    cout << total << " saved record(s) loaded." << endl;
}

void viewSavedApplicants() {
    ifstream file("applicants.txt");
    if (!file) {
        cout << "No saved records yet." << endl;
        return;
    }

    string labels[13] = {"Applicant Number", "Name", "Address", "Date of Birth", "Place of Birth",
                         "Contact Number", "School Name", "Grade Level", "Course/Program",
                         "Age", "General Average", "Resident of Malvar?", "Qualification Status"};
    string line;
    int field = 0;
    int number = 0;

    while (getline(file, line)) {
        if (field == 0) {
            number++;
            cout << "------------------------------------------------------" << endl;
        }
        cout << labels[field] << ": " << line << endl;
        field++;
        if (field == 13) {
            field = 0;
        }
    }

    file.close();

    if (number == 0) {
        cout << "No records found." << endl;
    }
}

void showReport() {
    int qualifiedCount = 0;
    int notQualifiedCount = 0;
    double sum = 0;
    int best = -1;

    for (int i = 0; i < total; i++) {
        if (status[i] == "Qualified") {
            qualifiedCount++;
            sum += averages[i];
            if (best == -1 || averages[i] > averages[best]) {
                best = i;
            }
        } else {
            notQualifiedCount++;
        }
    }

    cout << fixed << setprecision(2);
    cout << "------------------------------------------------------" << endl;
    cout << "                     Report" << endl;
    cout << "Total Applicants: " << total << endl;
    cout << "Qualified Applicants: " << qualifiedCount << endl;
    cout << "Not Qualified Applicants: " << notQualifiedCount << endl;
    if (total > 0) {
        cout << "Percentage Qualified: " << (qualifiedCount * 100.0 / total) << "%" << endl;
    }
    if (qualifiedCount > 0) {
        cout << "Average of Qualified Applicants: " << sum / qualifiedCount << endl;
        cout << "Best Qualified Applicant: " << record[best][0] << endl;
    }
    cout << "------------------------------------------------------" << endl;
}