#include <iostream>
#include <cstdlib>
#include <string>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <thread>
#include <algorithm>
#include <iterator>

using std::cout, std::cin, std::string, std::ofstream, std::ifstream;
using std::this_thread::sleep_for, std::chrono::milliseconds;
namespace fs = std::filesystem;

#define nl "\n"
#define LINE_DELAY 50

struct Person {
    string name;
    string occupation;
    int age;
} Cameron, Grant;

void set_info(Person group[], const int& size, std::fstream& file);
void display_info(const Person* person, int speed, const bool display_indices, const int index);
Person new_person(std::fstream& file);
void clearFile(const fs::path name);
void sleep(const int& ms);
void removePerson(const fs::path& filePath, int index);
int getNumPeople(std::fstream& file);

int main() {
    int size = 0;
    fs::path filePath;

    cout << "Enter existing file path: ";
    cin >> filePath;
    
    std::fstream myFile (filePath);

    if (!myFile.is_open()) {
        cout << "File not opened!";
        return -1;
    }

    while (true) {
        cout << nl << "Add new, remove, clear all, display, or exit? (add/remove/clear/display/exit): ";
        string choice;
        getline(cin >> std::ws, choice);

        if (choice == "add") {
            cout << "How many: ";
            cin >> size;
            
            Person *person_group = new Person[size];
            for (int i = 0; i < size; i++) {
                person_group[i] = new_person(myFile);
            }

            for (int i = 0; i < size; i++) {
                display_info(&person_group[i], LINE_DELAY, false, -1);
            }

            delete[] person_group;
            person_group = nullptr;
        }
        
        else if (choice == "remove") {
            int size = getNumPeople(myFile);
            if (size == 0) {
                cout << "Nobody to remove!" << nl;
                continue;
            }
            Person *person_group = new Person[size];

            myFile.clear();
            myFile.seekg(0, std::ios::beg);
            
            set_info(person_group, size, myFile);

            for (int i = 0; i < size; i++) {
                display_info(&person_group[i], LINE_DELAY, true, i + 1);
            }
            
            cout << "Which index to remove: ";
            int choice;
            cin >> choice;

            myFile.close(); //otherwise removeperson will give an error

            removePerson(filePath, choice - 1);
            cout << nl << "Done!" << nl;

            size--;
            delete[] person_group;
            person_group = new Person[size];

            std::fstream myFile (filePath);
             //reset the display so new changes show up
            set_info(person_group, size, myFile);

            for (int i = 0; i < size; i++) {
                display_info(&person_group[i], LINE_DELAY, false, -1);
            }
            
            delete[] person_group;
            person_group = nullptr;
        }

        else if (choice == "clear") {
            clearFile(filePath);
        }

        else if (choice == "display") {
            if (fs::is_empty(filePath)) {
                cout << "File is empty!";
                return -1;
            }
            int size = getNumPeople(myFile);
            Person *person_group = new Person[size];

            myFile.clear();
            myFile.seekg(0, std::ios::beg);
            
            set_info(person_group, size, myFile);

            for (int i = 0; i < size; i++) {
                display_info(&person_group[i], LINE_DELAY, false, -1);
            }
            
            delete[] person_group;
            person_group = nullptr;
        }

        else if (choice == "exit") {
            break;
        }

        else {
            cout << "Invalid choice." << nl;
        }
    }

    return 0;
}

void set_info(Person group[], const int& size, std::fstream& file) {
    for (int i = 0; i < size; i++) {
        std::string line = "";
        while(getline(file, line)) {
            if (line == ".") {
                break;
            }

            if (line.empty()) {
                cout << "Error reading file! Empty Line!" << nl;
            }

            switch(line[0]) {
                case '1':
                    group[i].name = line.substr(1);
                    break;
                case '2':
                    group[i].occupation = line.substr(1);
                    break;
                case '3':
                    group[i].age = std::stoi(line.substr(1));
                    break;
                default:
                    cout << "Unrecognized character." << nl;
                    break;
            }
        }
    }
}

void display_info(const Person* person, int speed, const bool display_indices, const int index) {
    if (!display_indices) {
        cout << "\n-------------------------------" << "\n";
        sleep(speed);
        cout << "Name: " << person->name << "\n";
        sleep(speed);
        cout << "Occupation: " << person->occupation << "\n";
        sleep(speed);
        cout << "Age: " << person->age << "\n";
        sleep(speed);
        cout << "-------------------------------" << "\n";
        sleep(speed);
    }
    else {
        cout << "\nIndex: " << index;
        cout << "\n-------------------------------" << "\n";
        sleep(speed);
        cout << "Name: " << person->name << "\n";
        sleep(speed);
        cout << "Occupation: " << person->occupation << "\n";
        sleep(speed);
        cout << "Age: " << person->age << "\n";
        sleep(speed);
        cout << "-------------------------------" << "\n";
        sleep(speed);
    }
}

Person new_person(std::fstream& file) {

    std::string name, occupation, str_age, line;
    cout << "\nChoose a name: ";
    getline(std::cin >> std::ws, name);
    cout << "Choose an occupation: ";
    getline(std::cin, occupation);
    cout << "Choose an age: ";
    getline(std::cin, str_age);

    int int_age = std::stoi(str_age);

    Person person;
    person.name = name;
    person.occupation = occupation;
    person.age = int_age;

    file.seekp(0, std::ios::end);
    file << "1" + name << "\n";
    file << "2" + occupation << "\n";
    file << "3" + str_age << "\n.\n";
    return person;
}

void clearFile(const fs::path name) {
    std::filesystem::resize_file(name, 0);
}

void sleep(const int& ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

void removePerson(const fs::path& filePath, int index) {
    if (index < 0) {
        cout << "Invalid selection!";
        return;
    }
    fs::path tempPath = filePath;
    tempPath += ".tmp";
    
    std::ifstream originalFile (filePath); std::ofstream newFile (tempPath);
    
    if (!newFile || !originalFile) {
        cout << "Error opening files!" << nl;
        return;
    }
    
    std::string line;
    int currentLine = 1;
    
    index *= 4;
    int targetLines[4] = {index, index + 1, index + 2, index + 3};
    
    while (getline(originalFile, line)) {
        if (std::find(std::begin(targetLines), std::end(targetLines), currentLine) == std::end(targetLines)) {
            newFile << line << "\n";
        }
        currentLine++;
    }
    
    originalFile.close(); newFile.close();
    
    fs::remove(filePath);
    fs::rename(tempPath, filePath);
}

int getNumPeople(std::fstream& file) {
    int linecount = 0;
    file.seekg(0, std::ios::beg);
    std::string line;

    while (getline(file, line)) {
        linecount++;
    }
    
    int size = linecount / 4;
    return size;
}
