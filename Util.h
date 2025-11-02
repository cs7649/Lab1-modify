#pragma once
#include <vector>
#include <map>
#include <string>
#include <sstream>
using namespace std;

// Break a string into vector of substrings based on de
vector<string> split(string text, char delim);

// Process config file for Market Data Retrieval
map<string, string> ProcessConfigData(string config_file);

// Call back function for storing fetched data in memory
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp);

struct DateStruct
{
	string year;
	string month;
	string day;
	string hour;
	string minute;
	string second;
	DateStruct(string year_, string month_, string day_, string hour_, string minute_, string second_) 
		:year(year_), month(month_), day(day_), hour(hour_), minute(minute_), second(second_) {}
	DateStruct(string year_, string month_, string day_)
		:year(year_), month(month_), day(day_) {}
};

// Convert Date (YYYY-MM-DD) to Date Struct
DateStruct DateStringToDateStruct(string sDate);

// Convert human readable date to Linux Epoch seconds
time_t DateToSeconds(int year, int month, int day, int hour = 0, int min = 0, int sec = 0);

// Convert Linux Epoch seconds to human reable date and time format
DateStruct SecondsToDateStruct(long linux_seconds);

std::string pad2(int v)