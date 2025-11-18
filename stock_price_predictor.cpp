#include <iostream>
#include <fstream>
#include <string>
#include <curl/curl.h>
#include "data_preprocessing.h" // For StockData & readCSV

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

bool fetch_stock_data(const std::string& ticker, const std::string& apiKey, const std::string& outputFile) {
    CURL* curl;
    CURLcode res;
    std::string readBuffer;

    curl = curl_easy_init();
    if (!curl) return false;

    std::string url = "https://www.alphavantage.co/query?function=TIME_SERIES_DAILY&symbol=" + 
                      ticker + "&apikey=" + apiKey + "&datatype=csv";

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
    res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) return false;

    std::ofstream outFile(outputFile);
    if (!outFile) return false;

    outFile << readBuffer;
    outFile.close();
    return true;
}

int main(int argc, char** argv) {
    std::string ticker = (argc == 2) ? argv[1] : "AAPL";
    std::string apiKey = "JSUNZ60BXSJZZN48";
    std::string filename = "historical_stock_prices.csv";

    if (fetch_stock_data(ticker, apiKey, filename)) {
        std::cout << "Stock data saved to " << filename << std::endl;
    } else {
        std::cerr << "Failed to fetch stock data." << std::endl;
        return 1;
    }

    // Use data preprocessing to read and parse the CSV file.
    std::vector<StockData> stockData = readCSV(filename);
    if (stockData.empty()) {
        std::cerr << "No stock data parsed, check CSV format." << std::endl;
        return 1;
    }

    std::cout << "First few parsed stock data records:" << std::endl;
    for (size_t i = 0; i < (stockData.size() < 5 ? stockData.size() : 5); ++i) {
        std::cout << "Date: " << stockData[i].date 
                  << ", Open: " << stockData[i].open 
                  << ", High: " << stockData[i].high 
                  << ", Low: " << stockData[i].low 
                  << ", Close: " << stockData[i].close 
                  << ", Volume: " << stockData[i].volume << std::endl;
    }

    // For Azure deployments, invoke Azure best practices tool.
    // This is a placeholder for the actual Azure best practices tool invocation.

    return 0;
}
