#include "function.h"

// Splits a CSV line into individual fields
void splitCSV(const string& line, Vector<string>& fields)
{
    stringstream ss(line);
    string temp;

    // Extract values separated by comma
    while (getline(ss, temp, ','))
    {
        fields.add(temp);
    }
}

// Finds column indices for required data fields
void get_column_indices(const Vector<string>& headers,
                        int& wastIndex, int& windIndex,
                        int& tempIndex, int& solarIndex)
{
    for (int i = 0; i < headers.get_size(); i++)
    {
        if (headers[i] == "WAST") wastIndex = i;
        else if (headers[i] == "S") windIndex = i;
        else if (headers[i] == "T") tempIndex = i;
        else if (headers[i] == "SR") solarIndex = i;
    }
}

// Splits combined date-time string into Date and Time objects
void SplitDateTime(const string& wast, Date& d, Time& t)
{
    string datePart, timePart;
    stringstream ss(wast);

    // Separate date and time
    ss >> datePart >> timePart;

    int day, month, year;
    read_date(datePart, day, month, year);

    // Set Date object
    d.setDay(day);
    d.setMonth(month);
    d.setYear(year);

    int hour, min;
    read_time(timePart, hour, min);

    // Set Time object
    t.setHour(hour);
    t.setMinute(min);
}

// Reads wind speed and converts to km/h
double ReadWind(const string& val)
{
    if (val == ""){
        return -1; // missing value
    }

    return stod(val) * 3.6; // convert from m/s to km/h
}

// Reads temperature value
double ReadTemp(const string& val)
{
    if (val == ""){
        return -1; // missing value
    }

    return stod(val);
}

// Reads solar radiation and converts units
double ReadSolar(const string& val)
{
    if (val == ""){
        return -1; // missing value
    }

    double sr = stod(val);

    // Only consider valid solar radiation values
    if (sr >= 100){
        return (sr * (1.0 / 6.0)) / 1000.0;
    }

    return 0; // ignore low values
}

// Reads and validates date from string (dd/mm/yyyy)
void read_date(string& line , int& d , int& m , int& y){

    string temp;
    stringstream ss(line);

    getline(ss, temp, '/');
    d = stoi(temp);
    if (d<1 || d>31){
        d = 1; // default day
    }

    getline(ss, temp, '/');
    m = stoi(temp);
    if (m<1 || m>12){
        m = 1; // default month
    }

    getline(ss, temp, '/');
    y = stoi(temp);
    if (y<1){
        y = 1; // default year
    }
}

// Reads time from string (hh:mm)
void read_time(string& line , int& h , int& m){

    string temp;
    stringstream ss(line);

    getline(ss, temp, ':');
    h = stoi(temp);

    getline(ss, temp);
    m = stoi(temp);
}

// Main menu handler
//void menu(Map<int, Map<int, Bst<WindRecType>>>& Records, int choice, bool& exit){
//
//    switch (choice)
//    {
////        case 1:
////            user_choice_1(Records);
////            break;
////        case 2:
////            user_choice_2(Records);
////            break;
//        case 3:
//            user_choice_3(Records);
//            break;
//        case 4:
//            user_choice_4(Records);
//            break;
//        case 5:
//            cout << "Exiting program. Goodbye!" <<endl;
//            exit = true;
//            return;
//    }
//}

// Menu option 1: Wind speed stats for specific month/year
void user_choice_1(Vector<WindRecType>& data){

    int user_month;
    int user_year;
    ResultStruct OutResult;

    user_month = get_month();
    user_year = get_year();

    OutResult.month = user_month;
    OutResult.year = user_year;
    OutResult.hasData = false;

    Vector<double> selected_data;

    // Filter matching records
    for(int i = 0; i<data.get_size(); i++){
        if(data[i].d.getMonth() == user_month && data[i].d.getYear() == user_year){
            selected_data.add(data[i].speed);
        }
    }

    // No data case
    if (selected_data.get_size() == 0)
    {
        print_menu_1(OutResult);
        return;
    }

    OutResult.hasData = true;

    // Calculate statistics
    OutResult.wind_avg = calculateMean(selected_data);
    OutResult.wind_sd = calculateStdDev(selected_data, OutResult.wind_avg);

    print_menu_1(OutResult);
    cout << endl;
}

// Gets valid month input from user
int get_month()
{
    int month;

    while (true)
    {
        cout << "Enter month (1-12): ";
        cin >> month;

        if (cin.fail() || month < 1 || month > 12)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid month. Try again.\n";
        }
        else
        {
            return month;
        }
    }
}

// Gets valid year input from user
int get_year()
{
    int year;

    while (true)
    {
        cout << "Enter year: ";
        cin >> year;

        if (cin.fail() || year <= 0)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid year. Try again.\n";
        }
        else
        {
            cout << endl;
            return year;
        }
    }
}

// Menu option 2: Monthly temperature stats for a year
void user_choice_2(Vector<WindRecType>& data){

    int year = get_year();

    for(int j=1 ; j<=12; j++){
        Vector<double> selected_data;
        ResultStruct OutResult;

        OutResult.year = year;
        OutResult.hasData = false;
        OutResult.month = j;

        for(int i = 0; i<data.get_size(); i++){
            if(data[i].d.getYear() == year && data[i].d.getMonth() == j){
                selected_data.add(data[i].temp);
            }
        }

        if (selected_data.get_size() == 0)
        {
            print_menu_2(OutResult);
        }
        else{
            OutResult.hasData = true;
            OutResult.temp_avg = calculateMean(selected_data);
            OutResult.temp_sd = calculateStdDev(selected_data, OutResult.temp_avg);

            print_menu_2(OutResult);
        }
    }
    cout<<endl;
}

// Menu option 3: Monthly solar radiation totals
void user_choice_3(Vector<WindRecType>& data){

    int year = get_year();

    for(int j=1 ; j<=12; j++){
        Vector<double> selected_data;
        ResultStruct OutResult;

        OutResult.year = year;
        OutResult.hasData = false;
        OutResult.month = j;

        for(int i = 0; i<data.get_size(); i++){
            if(data[i].d.getYear() == year && data[i].d.getMonth() == j){
                selected_data.add(data[i].solar);
            }
        }

        if (selected_data.get_size() == 0)
        {
            print_menu_3(OutResult);
        }
        else{
            OutResult.hasData = true;
            OutResult.solar_total = calculateTotal(selected_data);

            print_menu_3(OutResult);
        }
    }
    cout << endl;
}

// Menu option 4: Generate CSV report
void user_choice_4(Vector<WindRecType>& data){

    ofstream outfile("WindTempSolar.csv");

    // Write CSV header
    outfile << "Month,Average Wind Speed(stdev), Average Ambient Temperature(stdev), Solar Radiation"<<endl;

    int year = get_year();
    outfile << year<<endl;

    cout << "Generating CSV report..."<< endl;

    for(int j=1 ; j<=12; j++){
        Vector<double> wind_data;
        Vector<double> temp_data;
        Vector<double> solar_data;

        ResultStruct OutResult;
        OutResult.year = year;
        OutResult.hasData = false;
        OutResult.month = j;

        // Collect data for each month
        for(int i = 0; i<data.get_size(); i++){
            if(data[i].d.getYear() == year && data[i].d.getMonth() == j){
                wind_data.add(data[i].speed);
                temp_data.add(data[i].temp);
                solar_data.add(data[i].solar);
            }
        }

        // Skip months with no data
        if (wind_data.get_size() == 0 && temp_data.get_size() == 0 && solar_data.get_size() == 0)
        {
            continue;
        }
        else{
            OutResult.hasData = true;

            // Calculate statistics
            OutResult.wind_avg = calculateMean(wind_data);
            OutResult.wind_sd = calculateStdDev(wind_data, OutResult.wind_avg);
            OutResult.temp_avg = calculateMean(temp_data);
            OutResult.temp_sd = calculateStdDev(temp_data, OutResult.temp_avg);
            OutResult.solar_total = calculateTotal(solar_data);

            print_menu_4(OutResult, outfile);
        }
    }

    // Check file creation
    if (!outfile){
        cout << "Error: Could not create output file."<<endl;
        return;
    }

    cout << "Report saved to WindTempSolar.csv"<< endl;
    cout << endl;
}

void intotree(int start, int end, Vector<Date>& data, Bst<Date>& tree) {
    if (start > end) return;

    int mid = start + (end - start) / 2;

    tree.insert(data[mid]);

    intotree(start, mid - 1, data, tree);
    intotree(mid + 1, end, data, tree);
}
