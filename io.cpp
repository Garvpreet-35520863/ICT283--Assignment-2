#include "io.h"
#include "function.h"

// Reads file name from data_source.txt
Vector<string> load_file_name(){

    Vector<string> file_list;
    ifstream infile("data/data_sourCe.txt");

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

        if (!wind_rec.contains(tempYear))
            wind_rec.insert(tempYear, Map<int, Bst<WindRecType>>());

        if (!wind_rec.get(tempYear).contains(tempMonth))
            wind_rec.get(tempYear).insert(tempMonth, Bst<WindRecType>());

        wind_rec.get(tempYear).get(tempMonth).insert(record);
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
    cout << fixed << setprecision(1) << "Sample stdev: " << Result.wind_sd << endl<<endl;
}

// Prints result for menu option 2 (temperature stats)
void print_menu_2(ResultStruct& Result, bool year_exist){

    // No data case
    if (Result.hasData == false && year_exist == false)
    {
        cout <<(Result.year) << ": No Data for this year exist" << endl<<endl;
        return;
    }

    if (Result.hasData == false && year_exist == true)
    {
        cout << getMonthName(Result.month) << ": No Data" << endl<<endl;
        return;
    }

    // Display results
    cout << getMonthName(Result.month) <<": "<<endl;
    cout << fixed << setprecision(2) << "Average Temperature: " << Result.temp_avg << " C ," ;
    cout << fixed << setprecision(2) << "Sample stdev: " << Result.temp_sd << endl<<endl;
}

// Prints result for menu option 3 (solar radiation)
void print_menu_3(const ResultStruct& Result){

    // No data case
    if (Result.hasData == false)
    {
        cout << Result.year<< " Month "<< getMonthName(Result.month) << ": No Data" << endl;
        return;
    }

    // Display results
    cout << fixed << setprecision(2)<< Result.year << " "<< getMonthName(Result.month)<<endl
    <<"S_T :"<<Result.S_T << endl
    <<"S_R :"<<Result.S_R << endl
    <<"T_R :"<<Result.T_R << endl<<endl;
}

// Writes result to CSV file (menu option 4)
void print_menu_4(const Vector<ResultStruct>& Result, const int& year)
{
    ofstream outfile("WindTempSolar.csv");

    // Case 1: No data at all for the year
    if (Result.get_size()== 0)
    {
        outfile << year << endl;
        outfile << "No Data" << endl;

        cout << "No data for year " << year << " exists." << endl;
        cout << "Returning to menu..." << endl << endl;
        return;
    }

    // Header (as required)
    cout<<"Writing Data to Output file WindTempSolar.csv...."<<endl;
    outfile << year << endl;

    outfile << fixed << setprecision(2);

    for(int i=0; i<Result.get_size();++i){
    // Month name
        string monthName = getMonthName(Result[i].month);

        outfile << monthName << ",";

        // WIND
        if (Result[i].wind_avg == 0.0 && Result[i].wind_sd == 0.0 && Result[i].wind_mad == 0.0)
            outfile << " ,";
        else
            outfile << Result[i].wind_avg << "("
                    << Result[i].wind_sd << ", "
                    << Result[i].wind_mad << "),";

        // TEMP
        if (Result[i].temp_avg == 0.0 && Result[i].temp_sd == 0.0 && Result[i].temp_mad == 0.0)
            outfile << " ,";
        else
            outfile << Result[i].temp_avg << "("
                    << Result[i].temp_sd << ", "
                    << Result[i].temp_mad << "),";

        // SOLAR
        if (Result[i].solar_total == 0.0)
            outfile << " ";
        else
            outfile << Result[i].solar_total;

        outfile << endl;

        }
        cout<<"Outputfile Successfully Generated..."<<endl<<endl;
}
// print exit message
void print_menu_5(){

    cout << "Exiting program. Goodbye!" <<endl;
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
        default: return "N/A";
    }
}
