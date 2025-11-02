#pragma once

#include <string>

class Stock;

// Libcurl related
void RetrieveMarketData(const std::string& url_request, std::string& read_buffer);
void PopulateDailyTrades(const std::string& read_buffer, Stock& stock);
void PopulateIntradayTrades(const std::string& read_buffer, Stock& stock);
