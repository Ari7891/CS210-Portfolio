#include <iostream> 

#include <fstream> 

#include <map> 

#include <string> 

#include <limits> 

#include <stdexcept> 

#include <algorithm> 

#include <cctype> 



using namespace std;



// This function gets a valid integer from the user. 

// It repeats the prompt until the user enters a valid number. 

int getInteger(const string& prompt) {

    int userInput = 0;



    while (true) {

        cout << prompt;



        if (cin >> userInput) {

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            return userInput;

        }



        // Allow the program to exit gracefully if input ends. 

        if (cin.eof()) {

            return 4;

        }



        cout << "Invalid input. Please enter a whole number."

            << endl;



        cin.clear();

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    }

}



// This function gets a non-empty item name from the user. 

string getItemName() {

    string itemName;



    while (true) {

        cout << "Enter the grocery item: ";



        if (!getline(cin, itemName)) {

            return "";

        }



        // Reject empty or whitespace-only input. 

        if (itemName.find_first_not_of(" \t\r\n") != string::npos) {

            return itemName;

        }



        cout << "Item name cannot be empty. Try again."

            << endl;

    }

}



// GroceryTracker manages grocery purchases and item frequencies. 

class GroceryTracker {

private:



    // Stores each original grocery item and its purchase count. 

    map<string, int> itemFrequencies;



    // Converts a string to lowercase for case-insensitive searching. 

    string normalizeItem(const string& item) const {

        string normalizedItem = item;



        transform(

            normalizedItem.begin(),

            normalizedItem.end(),

            normalizedItem.begin(),

            [](unsigned char character) {

                return static_cast<char>(tolower(character));

            }

        );



        return normalizedItem;

    }



    // Saves all item frequencies to the backup file. 

    void saveData() const {

        ofstream outputFile("frequency.dat");



        if (!outputFile.is_open()) {

            throw runtime_error(

                "Unable to create frequency.dat."

            );

        }



        // Write every item and its frequency to the backup file. 

        for (const auto& item : itemFrequencies) {

            outputFile << item.first << " "

                << item.second << endl;

        }



        outputFile.close();



        // Check whether the file was saved successfully. 

        if (!outputFile) {

            throw runtime_error(

                "An error occurred while saving frequency.dat."

            );

        }

    }



public:



    // Constructor initializes the grocery tracking object. 

    GroceryTracker() {

        itemFrequencies.clear();

    }



    // Reads grocery purchases and creates the backup file. 

    void loadData() {

        ifstream inputFile(

            "CS210_Project_Three_Input_File.txt"

        );



        // Stop execution if the input file cannot be opened. 

        if (!inputFile.is_open()) {

            throw runtime_error(

                "Unable to open CS210_Project_Three_Input_File.txt."

            );

        }



        string item = "";



        // Read each grocery item and increment its frequency. 

        while (inputFile >> item) {

            itemFrequencies[item]++;

        }



        // Check for a file reading error. 

        if (inputFile.bad()) {

            throw runtime_error(

                "An error occurred while reading the input file."

            );

        }



        inputFile.close();



        // Automatically create the backup before displaying the menu. 

        saveData();

    }



    // Searches for an item and returns its purchase frequency. 

    int getFrequency(const string& searchItem) const {

        string normalizedSearch = normalizeItem(searchItem);



        // Compare items without considering capitalization. 

        for (const auto& item : itemFrequencies) {

            if (normalizeItem(item.first) == normalizedSearch) {

                return item.second;

            }

        }



        // Return zero if the item is not found. 

        return 0;

    }



    // Prompts the user to search for a grocery item. 

    void searchItem() const {

        string searchName = getItemName();



        if (searchName.empty()) {

            cout << "No item was entered." << endl;

            return;

        }



        int frequency = getFrequency(searchName);



        cout << "\nSearch Results" << endl;

        cout << "Item: " << searchName << endl;

        cout << "Times purchased: " << frequency << endl;

    }



    // Displays every grocery item and its purchase frequency. 

    void displayAllItems() const {

        cout << "\n===== Item Purchase Frequencies ====="

            << endl;



        for (const auto& item : itemFrequencies) {

            cout << item.first << " : "

                << item.second << endl;

        }

    }



    // Displays a histogram using asterisks for each purchase. 

    void displayHistogram() const {

        cout << "\n===== Grocery Item Histogram ====="

            << endl;



        for (const auto& item : itemFrequencies) {

            cout << item.first << " ";



            // Print one asterisk for each purchase. 

            for (int count = 0; count < item.second; count++) {

                cout << "*";

            }



            cout << endl;

        }

    }



    // Displays the main menu and processes user selections. 

    void runMenu() {

        int choice = 0;



        // Repeat the menu until the user selects option four. 

        while (choice != 4) {

            cout << "\n================================="

                << endl;

            cout << "       CORNER GROCER TRACKER"

                << endl;

            cout << "================================="

                << endl;

            cout << "1. Search for an item" << endl;

            cout << "2. Display all item frequencies" << endl;

            cout << "3. Display item histogram" << endl;

            cout << "4. Exit" << endl;

            cout << "================================="

                << endl;



            // Get and validate the user's menu selection. 

            choice = getInteger("Enter your choice (1-4): ");



            // Process the selected menu option. 

            switch (choice) {

            case 1:

                searchItem();

                break;



            case 2:

                displayAllItems();

                break;



            case 3:

                displayHistogram();

                break;



            case 4:

                cout << "\nThank you for using Corner Grocer!"

                    << endl;

                break;



            default:

                cout << "Invalid selection. Please choose 1, 2, 3, or 4."

                    << endl;

                break;

            }

        }

    }

};



// Main function starts the program and handles exceptions. 

int main() {



    try {

        // Create the grocery tracker object. 

        GroceryTracker tracker;



        // Load purchase records and create the backup file. 

        tracker.loadData();



        cout << "Grocery data loaded successfully." << endl;

        cout << "Backup file frequency.dat created successfully."

            << endl;



        // Display the menu after the backup has been created. 

        tracker.runMenu();

    }

    catch (const exception& error) {

        // Display an error message if an exception occurs. 

        cerr << "\nProgram Error: " << error.what() << endl;

        return 1;

    }



    return 0;
}