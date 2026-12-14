#include <iostream>
#include <cstdlib>
#include <string>
#include <fstream>
#include <filesystem>

using std::cout, std::cin, std::string, std::ofstream, std::ifstream;
#define nl "\n"

struct Person {
    string name;
    string occupation;
    int age;
} Cameron, Grant;

void set_info(Person group[], int size, std::fstream& file);
void display_info(Person* person);
Person new_person(std::fstream& file);
void clearFile(std::string name);

int main() {
    int size = 0;
    string choice;

    cout << "Clear? y/n: ";
    cin >> choice;
    if (choice == "y") {
        clearFile("info.txt");
    }

    std::fstream myFile ("info.txt");
    if (!myFile.is_open()) return -1;

    cout << "Add new or display current? (add/display): ";
    cin >> choice;

    if (choice == "add") {
        cout << "How many: ";
        cin >> size;
        
        Person *person_group = new Person[size];
        for (int i = 0; i < size; i++) {
            person_group[i] = new_person(myFile);
        }

        for (int i = 0; i < size; i++) {
            display_info(&person_group[i]);
        }
        myFile.close();
        delete[] person_group;
        person_group = nullptr;
    }

    else if (choice == "display") {
        int linecount = 0;
        myFile.seekg(0, std::ios::beg);

        while (getline(myFile, choice)) {
            linecount++;
        }
        int size = linecount / 4;
        Person *person_group = new Person[size];

        myFile.clear();
        myFile.seekg(0, std::ios::beg);
        
        set_info(person_group, size, myFile);

        for (int i = 0; i < size; i++) {
            display_info(&person_group[i]);
        }
        delete[] person_group;
        person_group = nullptr;
    }

    return 0;
}

void set_info(Person group[], int size, std::fstream& file) {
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

void display_info(Person* person) {
    cout << "\n-------------------------------" << "\n";
    cout << "Name: " << person->name << "\n";
    cout << "Occupation: " << person->occupation << "\n";
    cout << "Age: " << person->age << "\n";
    cout << "-------------------------------" << "\n";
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

void clearFile(std::string name) {
    std::filesystem::resize_file(name, 0);
}