#include "function.h"

typedef Map<int, Map<int, Bst<WindRecType>>> WeatherDB;

// Main program entry point
int main()
{
    // Load file name from config file
    Vector<string> data_file = load_file_name();

    // Exit if file name not found
    if(data_file.get_size() == 0){
        return 0;
    }

    // Vector to store all wind records
    WeatherDB wind_data;

    bool file_opened = false;

    for(int i=0 ; i<data_file.get_size() ; i++){
    // Create full file path
        string path = "data/" + data_file[i];

        // Load data from file
        if(load_data(path , wind_data)){
            file_opened = true;
        }
    }
    // If file loaded successfully, show menu
    if(file_opened){
        Balanced_tree(wind_data);
        cout << "Data file loaded successfully.\n";

        int choice;
        bool user_exit = false;

        // Menu loop
        do{
            cout << "-----Weather Data Analysis Menu-----" << endl;
            cout << "1. Average Wind Speed and Standard Deviation for given month and year" << endl;
            cout << "2. Average ambient air temperature and standard deviation for each month of a specified year" << endl;
            cout << "3. sPCC for a specified month of each year" << endl;
            cout << "4. Average wind speed (km/h), average ambient air temperature and total solar radiation in kWh/m2 for each month of a specified year.)" << endl;
            cout << "5. Quit" << endl;

            // Get user input
            cout << "Enter your choice(1-5): ";
            cin >> choice;
            cout <<endl;

            // Validate input
            if (cin.fail() || choice < 1 || choice > 5)
            {
                cin.clear();               // reset fail state
                cin.ignore(1000, '\n');    // discard invalid input
                cout << "Invalid choice. Please try again." << endl;
            }
            else
            {
                // Call menu handler
                menu(wind_data, choice, user_exit);
            }

        }while(!user_exit); // Repeat until user exits
    }

    return 0;
}
