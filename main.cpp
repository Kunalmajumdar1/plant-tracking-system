#include <iostream>
#include <string>
#include <fstream>
#include <limits>
using namespace std;

class tree {
    string plant_name;
    string plant_type;
    string plant_date;
    string growth_rate;
    string watering_day;
    string search_plant;

public:
    void inputdata() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter the plant name : ";
        getline(cin, plant_name);

        cout << "Enter the plant type : ";
        getline(cin, plant_type);

        cout << "Enter the plant date (DD/MM/YYYY): ";
        getline(cin, plant_date);

        cout << "Enter the growth rate : ";
        getline(cin, growth_rate);

        cout << "Enter the watering day : ";
        getline(cin, watering_day);
    }

    void savedata() {
        ofstream file("plant.txt", ios::app);
        if (!file) {
            cout << "File not found!" << endl;
            return;
        }

        file << "plantname : " << plant_name << endl;
        file << "planttype : " << plant_type << endl;
        file << "plantdate : " << plant_date << endl;
        file << "growth rate : " << growth_rate << endl;
        file << "water day : " << watering_day << endl;
        file << "--------------------" << endl;

        file.close();
        cout << "\n✅ Data saved successfully!\n";
    }

    void searchdata() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter the plant name to search : ";
        getline(cin, search_plant);

        ifstream file("plant.txt");
        if (!file) {
            cout << "File not found!" << endl;
            return;
        }

        string line;
        bool found = false;
        cout << "\n🔍 Searching...\n";
        while (getline(file, line)) {
            if (line.find("plantname : " + search_plant) != string::npos) {
                cout << line << endl;
                for (int i = 0; i < 5 && getline(file, line); i++) {
                    if (line.find("--------------------") != string::npos)
                        break;
                    cout << line << endl;
                }
                found = true;
                break;
            }
        }

        if (!found)
            cout << "\n❌ Plant not found.\n";

        file.close();
    }

    void deletedata() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter the plant name to delete : ";
        getline(cin, search_plant);

        ifstream file("plant.txt");
        ofstream tempfile("temp.txt");

        if (!file || !tempfile) {
            cout << "File not found!" << endl;
            return;
        }

        string line;
        bool skip = false, found = false;
        while (getline(file, line)) {
            if (line.find("plantname : " + search_plant) != string::npos) {
                found = true;
                skip = true;
                while (getline(file, line)) {
                    if (line.find("--------------------") != string::npos)
                        break;
                }
                continue;
            }
            tempfile << line << endl;
        }

        file.close();
        tempfile.close();
        remove("plant.txt");
        rename("temp.txt", "plant.txt");

        if (found)
            cout << "\n✅ Plant record deleted successfully.\n";
        else
            cout << "\n❌ Plant not found.\n";
    }

    void display() {
        ifstream file("plant.txt");
        if (!file) {
            cout << "File not found!" << endl;
            return;
        }

        string line;
        cout << "\n📘 All Plant Records:\n";
        while (getline(file, line))
            cout << line << endl;

        file.close();
    }
};

int main() {
    tree t;
    int choice;

    do {
        cout << "\n🌿 PLANT TRACKING SYSTEM 🌿";
        cout << "\n1. Add Data";
        cout << "\n2. Display Data";
        cout << "\n3. Search Data";
        cout << "\n4. Delete Data";
        cout << "\n5. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            t.inputdata();
            t.savedata();
            break;
        case 2:
            t.display();
            break;
        case 3:
            t.searchdata();
            break;
        case 4:
            t.deletedata();
            break;
        case 5:
            cout << "\n👋 Exiting program...\n";
            break;
        default:
            cout << "\n❌ Invalid choice! Please enter a valid number.\n";
        }

    } while (choice != 5);

    return 0;
}
