#include <fstream>
#include <sstream>
#include <map>
#include <string>
#include <stdexcept>
#include <iomanip>
#include "Util.h"

std::vector<std::string> split(const std::string& text, char delim) {
    std::vector<std::string> vec;
    std::stringstream ss(text);
    std::string item;
    while (std::getline(ss, item, delim)) {
        vec.push_back(item);
    }
    return vec;
}

std::map<std::string, std::string> ProcessConfigData(const std::string& config_file)
{
    std::map<std::string, std::string> config_map;
    std::ifstream fin(config_file);
    if (!fin) {
        throw std::runtime_error("Failed to open config file: " + config_file);
    }
    std::string line;
    while (std::getline(fin, line)) {
        auto pos = line.find(':');
        if (pos != std::string::npos) {
            std::string name = line.substr(0, pos);
            std::string value = line.substr(pos + 1);
            config_map[name] = value;
        }
    }
    return config_map;
}

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

DateStruct DateStringToDateStruct(string sDate)
{
	string year = sDate.substr(0, sDate.find_first_of('-'));
	string day = sDate.substr(sDate.find_last_of('-') + 1);
	sDate.erase(sDate.find_last_of('-'));
	string month = sDate.erase(0, sDate.find_first_of('-') + 1);
	return DateStruct(year, month, day);
}

time_t DateToSeconds(int year, int month, int day, int hour, int min, int sec)
{
	tm t{};
	t.tm_year = year - 1900;
	t.tm_mon = month - 1;
	t.tm_mday = day;
	t.tm_hour = hour;
	t.tm_min = min;
	t.tm_sec = sec;
	t.tm_isdst = -1;

	time_t time_since_epoch = mktime(&t);
	return time_since_epoch;
}

DateStruct SecondsToDateStruct(long linux_seconds)
{
	time_t time_seconds = static_cast<time_t>(linux_seconds);
	tm* time_info = localtime(&time_seconds);
	int year = time_info->tm_year + 1900;
	int month = time_info->tm_mon + 1;
	int day = time_info->tm_mday;
	int hour = time_info->tm_hour;
	int minute = time_info->tm_min;
	int second = time_info->tm_sec;
	return DateStruct(
		to_string(year),
		pad2(month),
		pad2(day),
		pad2(hour),
		pad2(minute),
		pad2(second)
	);
}

std::string pad2(int v)
{
	std::ostringstream os;
	os << std::setw(2) << std::setfill('0') << v;
	return os.str();
}