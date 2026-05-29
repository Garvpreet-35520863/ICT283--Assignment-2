#include "io.h"
#include "function.h"

// Reads file name from data_source.txt
Vector<string> load_file_name(){

    Vector<string> file_list;
    ifstream infile("data/data_source.txt");

    // Check if file opened successfully
    if (!infile)
    {
        cout << "Error opening data_source.txt" << endl;
        return file_list;
    }
    string file_name;
    while(getline(infile, file_name)){

        file_list.add(file_name);
    }

    return file_list;
}

// Loads data from CSV file into vector of records
bool load_data (string file , Map<int, Map<int, Bst<WindRecType>>>& wind_rec){

    ifstream data(file);

    // Check if file opened successfully
    if (!data)
    {
        cout << "Error opening data file: " << file << endl;
        return false;
    }

    string line;

    // Read header line
    getline(data, line);

    Vector<string> headers;
    splitCSV(line, headers);

    int wastIndex = -1;
    int windIndex = -1;
    int tempIndex = -1;
    int solarIndex = -1;

    // Find column positions
    get_column_indices(headers, wastIndex, windIndex, tempIndex, solarIndex);

    // Read each data row
    while (getline(data, line))
    {
        Vector<string> fields;
        splitCSV(line, fields);

        WindRecType record;

        // Extract date and time
        SplitDateTime(fields[wastIndex], record.d, record.t);

        // Read values
        record.speed = ReadWind(fields[windIndex]);
        record.temp = ReadTemp(fields[tempIndex]);
        record.solar = ReadSolar(fields[solarIndex]);

        // Store record
        int tempMonth = record.d.getMonth();
        int tempYear = record.d.getYear();

        wind_rec[tempYear][tempMonth].insert(record);
    }

    data.close();
    return true;
}

// Prints result for menu option 1 (wind stats)
void print_menu_1(ResultStruct& Result){

    // No data case
    if (Result.hasData == false)
    {
        cout << getMonthName(Result.month) << " " << Result.year << ": No Data" << endl <<endl;
        return;
    }

    // Display results
    cout << getMonthName(Result.month) << " " << Result.year << ":" << endl;
    cout << fixed << setprecision(1) << "Average speed: " << Result.wind_avg << " km/h" << endl;
    cout << fixed << setprecision(1) << "Sample stdev: " << Result.wind_sd << endl;
}

// Prints result for menu option 2 (temperature stats)
void print_menu_2(ResultStruct& Result){

    // No data case
    if (Result.hasData == false)
    {
        cout << getMonthName(Result.month) << ": No Data" << endl;
        return;
    }

    // Display results
    cout << getMonthName(Result.month) <<": "<<endl;
    cout << fixed << setprecision(1) << "Average Temperature: " << Result.temp_avg << " C ," ;
    cout << fixed << setprecision(1) << "Sample stdev: " << Result.temp_sd << endl;
}

// Prints result for menu option 3 (solar radiation)
void print_menu_3(ResultStruct& Result){

    // No data case
    if (Result.hasData == false)
    {
        cout << "Month "<< getMonthName(Result.month) << ": No Data" << endl;
        return;
    }

    // Display results
    cout << fixed << setprecision(1) << "Month "<< getMonthName(Result.month) <<": "<<Result.solar_total << " kWh/m2" << endl;
}

// Writes result to CSV file (menu option 4)
void print_menu_4(ResultStruct& Result, ofstream& output){

    output << fixed << setprecision(1)
           << getMonthName(Result.month) << ","
           << Result.wind_avg << "(" << Result.wind_sd << "),"
           << Result.temp_avg << "(" << Result.temp_sd << "),"
           << Result.solar_total << endl;
}

// Converts month number to month name
string getMonthName(int month)
{
    switch(month)
    {
        case 1: return "January";
        case 2: return "February";
        case 3: return "March";
        case 4: return "April";
        case 5: return "May";
        case 6: return "June";
        case 7: return "July";
        case 8: return "August";
        case 9: return "September";
        case 10: return "October";
        case 11: return "November";
        case 12: return "December";
    }
    return "N/A";
}
