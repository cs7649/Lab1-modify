#include <stdexcept>
#include <iostream>
#include <cstring>
#include <jsoncpp/json/json.h>
#include <curl/curl.h>

#include "Stock.h"
#include "MarketData.h"
#include "Util.h"

// Retrieve market data from the given URL and store the response in read_buffer.
// Throws std::runtime_error on failure.
void RetrieveMarketData(const std::string& url_request, std::string& read_buffer)
{
    curl_global_init(CURL_GLOBAL_ALL);
    CURL* handle = curl_easy_init();
    if (!handle)
    {
        throw std::runtime_error("curl_easy_init failed");
    }

    curl_easy_setopt(handle, CURLOPT_URL, url_request.c_str());
    curl_easy_setopt(handle, CURLOPT_USERAGENT, "Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:74.0) Gecko/20100101 Firefox/74.0");
    curl_easy_setopt(handle, CURLOPT_SSL_VERIFYPEER, 0);
    curl_easy_setopt(handle, CURLOPT_SSL_VERIFYHOST, 0);
    curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(handle, CURLOPT_WRITEDATA, &read_buffer);

    CURLcode status = curl_easy_perform(handle);
    if (status != CURLE_OK) {
        curl_easy_cleanup(handle);
        throw std::runtime_error(std::string("curl_easy_perform() failed: ") + curl_easy_strerror(status));
    }

    std::cout << read_buffer << std::endl;
    curl_easy_cleanup(handle);
    
}

// Parse the JSON buffer and populate the Stock object with daily trades.
// Throws std::runtime_error on JSON parsing failure.
void PopulateDailyTrades(const std::string& read_buffer, Stock& stock)
{
    Json::Reader reader;
    Json::Value root;
    bool parsingSuccessful = reader.parse(read_buffer.c_str(), read_buffer.c_str() + read_buffer.size(), root);
    if (!parsingSuccessful)
    {
        throw std::runtime_error("Failed to parse JSON: " + reader.getFormattedErrorMessages());
    }

    std::cout << "\nSucceed in parsing json\n" << root << std::endl;
    for (auto itr = root.begin(); itr != root.end(); ++itr)
    {
        std::string date = (*itr)["date"].asString();
        float open = (*itr)["open"].asFloat();
        float high = (*itr)["high"].asFloat();
        float low = (*itr)["low"].asFloat();
        float close = (*itr)["close"].asFloat();
        float adjusted_close = (*itr)["adjusted_close"].asFloat();
        long int volume = (*itr)["volume"].asInt64();
        DailyTrade aTrade(date, open, high, low, close, adjusted_close, volume);
        stock.addDailyTrade(aTrade);
    }
}

// Parse the JSON buffer and populate the Stock object with intraday trades.
// Throws std::runtime_error on JSON parsing failure.
void PopulateIntradayTrades(const std::string& read_buffer, Stock& stock)
{
    Json::Reader reader;
    Json::Value root;
    bool parsingSuccessful = reader.parse(read_buffer.c_str(), read_buffer.c_str() + read_buffer.size(), root);
    if (!parsingSuccessful)
    {
        throw std::runtime_error("Failed to parse JSON: " + reader.getFormattedErrorMessages());
    }

    std::cout << "\nSucceed in parsing json\n" << root << std::endl;
    for (auto itr = root.begin(); itr != root.end(); ++itr)
    {
        time_t timestamp = (*itr)["timestamp"].asInt64();
        struct tm* tm = localtime(&timestamp);
        char date_buffer[128] = {0};
        char time_buffer[128] = {0};
        strftime(date_buffer, sizeof(date_buffer), "%Y-%m-%d", tm);
        strftime(time_buffer, sizeof(time_buffer), "%H:%M:%S", tm);

        float open = (*itr)["open"].asFloat();
        float high = (*itr)["high"].asFloat();
        float low = (*itr)["low"].asFloat();
        float close = (*itr)["close"].asFloat();
        long volume = (*itr)["volume"].asInt64();
        IntradayTrade aTrade(std::string(date_buffer), std::string(time_buffer), open, high, low, close, static_cast<int>(volume));
        stock.addIntradayTrade(aTrade);
    }
}
