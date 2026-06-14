#include "function.h"

typedef Map<int, Map<int, Bst<WindRecType>>> WeatherDB;
typedef Map<int, Bst<WindRecType>> WeatherMonth;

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
void menu(WeatherDB& Records, int choice, bool& exit){

    switch (choice)
    {
        case 1:
            user_choice_1(Records);
            break;
        case 2:
            user_choice_2(Records);
            break;
        case 3:
            user_choice_3(Records);
            break;
        case 4:
            user_choice_4(Records);
            break;
        case 5:
            print_menu_5();
            exit = true;
            return;
        default:
            return;
    }
}

// Menu option 1: Wind speed stats for specific month/year
void user_choice_1(WeatherDB& data){

    int user_month;
    int user_year;
    ResultStruct OutResult;

    user_year = get_year();
    user_month = get_month();

    OutResult.month = user_month;
    OutResult.year = user_year;
    OutResult.hasData = false;

    if(!data.contains(user_year)){
        print_menu_1(OutResult);
        return;
    }
    if (!(data.get(user_year).contains(user_month))){
        print_menu_1(OutResult);
        return;
    }

    OutResult.hasData = true;
    DataStorage<WindRecType>::reset();
    Bst<WindRecType>& Selected_Data = data.get(user_year).get(user_month);
    Selected_Data.inOrder(DataStorage<WindRecType>::collect);

    Vector<double> W_data;

    for (int i = 0; i < DataStorage<WindRecType>::size(); i++){
        W_data.add(DataStorage<WindRecType>::get(i).speed);
    }

    // Calculate statistics
    OutResult.wind_avg = calculateMean(W_data);
    OutResult.wind_sd = calculateStdDev(W_data, OutResult.wind_avg);

    print_menu_1(OutResult);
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
void user_choice_2(WeatherDB& data){

    int year = get_year();
    ResultStruct Result;
    Result.hasData = false;
    Result.year = year;

    if(!data.contains(year)){
        print_menu_2(Result, false);
        return;
    }
    WeatherMonth& data_month = data.get(year);
    for(int i =1; i<=12; i++){

        Result.month = i;
        if(!data_month.contains(i)){
        print_menu_2(Result, true);
        continue; }

        Result.hasData = true;

        DataStorage<WindRecType>::reset();
        data_month.get(i).inOrder(DataStorage<WindRecType>::collect);

        Vector<double> T_data;
        for(int j =0; j<DataStorage<WindRecType>::size(); j++){
            T_data.add(DataStorage<WindRecType>::get(j).temp);
        }

        Result.temp_avg = calculateMean(T_data);
        Result.temp_sd = calculateStdDev(T_data, Result.temp_avg);

        print_menu_2(Result, true);
    }

}

// Menu option 3: Monthly solar radiation totals
void user_choice_3(WeatherDB& data){

    int month = get_month();

    ResultStruct Result;
    Result.hasData = false;
    Result.month = month;

    for(map<int, Map<int, Bst<WindRecType>>>::iterator outpair = data.begin(); outpair!= data.end(); ++outpair){
        Result.year = outpair->first;
        if(!data.get(outpair->first).contains(month)){
        print_menu_3(Result);
        continue;
    }
        DataStorage<WindRecType>::reset();
        outpair->second.get(month).inOrder(DataStorage<WindRecType>::collect);

        Vector<double> S_data;
        Vector<double> T_data;
        Vector<double> R_data;

        for (int i = 0; i < DataStorage<WindRecType>::size(); i++)
    {
        S_data.add(DataStorage<WindRecType>::get(i).speed);
        T_data.add(DataStorage<WindRecType>::get(i).temp);
        R_data.add(DataStorage<WindRecType>::get(i).solar);
    }

        if(S_data.get_size() == 0 ||
           T_data.get_size() == 0 ||
           R_data.get_size() == 0){
            continue;
        }

        Result.hasData = true;

        double spcc_result = sPCC(S_data, T_data);
        Result.S_T = spcc_result;
        spcc_result = sPCC(S_data, R_data);
        Result.S_R = spcc_result;
        spcc_result = sPCC(T_data, R_data);
        Result.T_R = spcc_result;

        print_menu_3(Result);
    }
}

// Menu option 4: Generate CSV report
void user_choice_4(WeatherDB& data){

    Vector<ResultStruct> Result_data;

    int year = get_year();

    if(!data.contains(year)){
        print_menu_4(Result_data, year);
        return;
    }

    WeatherMonth& temp = data.get(year);

    for(map<int, Bst<WindRecType>>::iterator n = temp.begin(); n!= temp.end(); ++n){

        ResultStruct Result;
        DataStorage<WindRecType>::reset();
        int month = n->first;
        temp.get(month).inOrder(DataStorage<WindRecType>::collect);

        Vector<double> S_data;
        Vector<double> T_data;
        Vector<double> R_data;

        for (int i = 0; i < DataStorage<WindRecType>::size(); i++)
    {
        S_data.add(DataStorage<WindRecType>::get(i).speed);
        T_data.add(DataStorage<WindRecType>::get(i).temp);
        R_data.add(DataStorage<WindRecType>::get(i).solar);
    }

        if(S_data.get_size()!= 0 && T_data.get_size()!= 0 && R_data.get_size()!= 0){

            Result.hasData = true;}

        Result.month = month;
        Result.wind_avg = calculateMean(S_data);
        Result.wind_sd = calculateStdDev(S_data, Result.wind_avg);
        Result.wind_mad = mad(S_data);
        Result.temp_avg = calculateMean(T_data);
        Result.temp_sd = calculateStdDev(T_data, Result.temp_avg);
        Result.temp_mad = mad(T_data);
        Result.solar_total = calculateTotal(R_data);

        Result_data.add(Result);
        }
        print_menu_4(Result_data, year);

}

void intotree(int start, int end, Vector<WindRecType>& data, Bst<WindRecType>& tree) {
    if (start > end) return;

    int mid = start + (end - start) / 2;

    tree.insert(data[mid]);

    intotree(start, mid - 1, data, tree);
    intotree(mid + 1, end, data, tree);
}
// Get data from tree
Vector<WindRecType> Retrieve_Record(Bst<WindRecType>& tree){

    DataStorage<WindRecType>::reset();
    tree.inOrder(DataStorage<WindRecType>::collect);

    Vector<WindRecType> data;
    for(int i = 0; i < DataStorage<WindRecType>::size() ; i++){
        data.add(DataStorage<WindRecType>::get(i));
    }
    return data;
}

// create a balanced tree
void Balanced_tree(WeatherDB& Data)
{
    for (map<int, Map<int, Bst<WindRecType>>>::iterator outpair = Data.begin();
         outpair != Data.end(); ++outpair)
    {
        for (map<int, Bst<WindRecType>>::iterator n = outpair->second.begin();
             n != outpair->second.end(); ++n)
        {
            Vector<WindRecType> temp_data = Retrieve_Record(n->second);

            Bst<WindRecType> newTree;

            intotree(0, temp_data.get_size() - 1, temp_data, newTree);

            n->second = newTree;
        }
    }
}


