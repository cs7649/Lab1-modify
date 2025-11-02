#include "Stock.h"
#include "MarketData.h"
#include "Database.h"
#include "Util.h"
#include <map>
#include <stdio.h>
#include <string.h>
#include <stdexcept>

using namespace std;

int main(void)
{
    try
    {
        string database_name = "MarketData.db";
        cout << "Opening MarketData.db ..." << endl;
        sqlite3* db = NULL;
        OpenDatabase(database_name.c_str(), db);

        bool bCompleted = false;
        char selection;

        map<string, Stock> stockMap;

        while (!bCompleted)
        {
            cout << endl;
            cout << "Menu" << endl;
            cout << "========" << endl;
            cout << "A - Create DailyTrades and Intraday Trades Tables" << endl;
            cout << "B - Retrieve Daily Trade and Intraday Trade Data" << endl;
            cout << "C - Populate DailyTrades and IntradayTrades Table" << endl;
            cout << "D - Retrieve Data from DailyTrades and IntradayTrades Tables" << endl;

            cout << "X - Exit" << endl << endl;

            cout << "Enter selection: ";
            std::cin >> selection;

            switch (selection)
            {
            case 'A':
            case 'a':
            {
                // Drop the table if exists
                cout << "Drop DailyTrades table if exists" << endl;
                string sql_DropaTable = "DROP TABLE IF EXISTS DailyTrades";
                DropTable(db, sql_DropaTable.c_str());

                cout << "Drop IntradayTrades table if exists" << endl;
                sql_DropaTable = "DROP TABLE IF EXISTS IntradayTrades";
                DropTable(db, sql_DropaTable.c_str());

                cout << "Creating DailyTrades table" << endl;
                string sql_CreateTable = string("CREATE TABLE IF NOT EXISTS DailyTrades ")
                +    "(Symbol CHAR(20) NOT NULL,"
                +    "Date CHAR(20) NOT NULL,"
                +    "Open REAL NOT NULL,"
                +    "High REAL NOT NULL,"
                +    "Low REAL NOT NULL,"
                +    "Close REAL NOT NULL,"
                +    "Adjusted_close REAL NOT NULL,"
                +    "Volume INT NOT NULL,"
                +    "PRIMARY KEY(Symbol, Date),"
                +    "Foreign Key(Symbol) references Stocks(Symbol)\n"
                +    "ON DELETE CASCADE\n"
                +    "ON UPDATE CASCADE"
                +    ");";
                ExecuteSQL(db, sql_CreateTable.c_str());
                cout << "DailyTrades table created successfully" << endl;

                cout << "Creating IntradayTrades table" << endl;
                sql_CreateTable = string("CREATE TABLE IF NOT EXISTS IntradayTrades ")
                +    "(Symbol CHAR(20) NOT NULL,"
                +    "Date CHAR(20) NOT NULL,"
                +    "Timestamp CHAR(20) NOT NULL,"
                +    "Open REAL NOT NULL,"
                +    "High REAL NOT NULL,"
                +    "Low REAL NOT NULL,"
                +    "Close REAL NOT NULL,"
                +    "Volume INT NOT NULL,"
                +    "PRIMARY KEY(Symbol, Date, Timestamp),"
                +    "Foreign Key(Symbol, Date) references DailyTrades(Symbol, Date)\n"
                +    "ON DELETE CASCADE\n"
                +    "ON UPDATE CASCADE\n"
                +    ");";
                ExecuteSQL(db, sql_CreateTable.c_str());
                cout << "IntradayTrades table created successfully" << endl;

                break;
            }
            case 'B':
            case 'b':
            {
                string sConfigFile = "config.csv";
                map<string, string> config_map = ProcessConfigData(sConfigFile);

                string daily_url_common = config_map["daily_url_common"];
                string intraday_url_common = config_map["intraday_url_common"];
                string start_date = config_map["start_date"];
                string end_date = config_map["end_date"];
                string api_token = config_map["api_token"];
                vector<string> symbols = split(config_map["symbol"], ',');
            
                for (vector<string>::iterator itr = symbols.begin(); itr != symbols.end(); itr++)
                {
                    Stock aStock(*itr);
                    string daily_data_url_request = daily_url_common + *itr + ".US?" +
                        "from=" + start_date + "&to=" + end_date + "&api_token=" + api_token + "&period=d&fmt=json";
                    string daily_market_data;
                    RetrieveMarketData(daily_data_url_request, daily_market_data);
                    PopulateDailyTrades(daily_market_data, aStock);
                    DateStruct start_date_struct = DateStringToDateStruct(start_date);
                    time_t start_date_seconds = DateToSeconds(
                        stoi(start_date_struct.year),
                        stoi(start_date_struct.month),
                        stoi(start_date_struct.day)
                    );
                    DateStruct end_date_struct = DateStringToDateStruct(end_date);
                    time_t end_date_seconds = DateToSeconds(
                        stoi(end_date_struct.year),
                        stoi(end_date_struct.month),
                        stoi(end_date_struct.day)
                    );
                    string intraday_data_url_request = intraday_url_common + *itr + ".US?"
                        + "from=" + to_string(start_date_seconds) + "&to=" + to_string(end_date_seconds)
                        + "&api_token=" + api_token + "&interval=5m&fmt=json";
                    string intraday_market_data;
                    RetrieveMarketData(intraday_data_url_request, intraday_market_data);
                    PopulateIntradayTrades(intraday_market_data, aStock);
                    stockMap[*itr] = aStock;
                    cout << aStock << endl;
                }
          
                break;
            }
            case 'C':
            case 'c':
            {
              
                for (map<string, Stock>::iterator stock_itr = stockMap.begin(); stock_itr != stockMap.end(); stock_itr++)
                {
                     string symbol = stock_itr->first;
                    const vector<DailyTrade>& daily_trades = stock_itr->second.GetDailyTrades();
                    for (vector<DailyTrade>::const_iterator itr = daily_trades.begin(); itr != daily_trades.end(); itr++)
                    {
                        char sql_Insert[512];
                        memset(sql_Insert, '\0', sizeof(sql_Insert));
                        sprintf(sql_Insert, "INSERT INTO DailyTrades(symbol, date, open, high, low, close, adjusted_close, volume), VALUES(\"%s\", \"%s\", %.4f, %.4f, %.4f, %.4f, %.4f, %d)",
                        symbol.c_str(), itr->GetDate().c_str(), itr->GetOpen(), itr->GetHigh(), itr->GetLow(),
                        itr->GetClose(), itr->GetAdjustedClose(), itr->GetVolume());
                        ExecuteSQL(db, sql_Insert);
                    }
                    cout << "Daily trades inserted for " << symbol << endl;

                    const vector<IntradayTrade>& intraday_trades = stock_itr->second.GetIntradayTrades();
                    for (vector<IntradayTrade>::const_iterator itr = intraday_trades.begin(); itr != intraday_trades.end(); itr++)
                    {
                        char sql_Insert[512];
                        memset(sql_Insert, '\0', sizeof(sql_Insert));
                        sprintf(sql_Insert, "INSERT INTO DailyTrades(symbol, date, timestamp, open, high, low, close, volume), VALUES(\"%s\", \"%s\", \"%s\", %.4f, %.4f, %.4f, %.4f, %d)",
                        symbol.c_str(), itr->GetDate().c_str(), itr->GetTimestamp().c_str(), itr->GetOpen(), itr->GetHigh(), itr->GetLow(),
                        itr->GetClose(), itr->GetVolume());
                        ExecuteSQL(db, sql_Insert);
                    }
                }

                break;
            }
            case 'D':
            case 'd':
            {
                cout << "\n=== Daily Trades Data ===" << endl;
                string sql_Select = "SELECT * FROM DailyTrades";
                ShowTable(db, sql_Select.c_str());
                
                cout << "\n=== Intraday Trades Data ===" << endl;
                sql_Select = "SELECT * FROM IntradayTrades";
                ShowTable(db, sql_Select.c_str());
                              
                break;
            }
  
            case 'X':
            case 'x':
                bCompleted = true;
                break;

            default:
                std::cout << "\n Invalid selection";
                break;
            }
        }

        cout << "Closing MarketDataDB.db ..." << endl;
        CloseDatabase(db);

    }
    catch (const std::exception& ex)
    {
        std::cerr << "Exception occurred: " << ex.what() << std::endl;
        return 1;
    }
    catch (...)
    {
        std::cerr << "Unknown error occurred." << std::endl;
        return 2;
    }

    return 0;
}

