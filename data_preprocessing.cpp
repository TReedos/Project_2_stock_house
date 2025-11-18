#include "data_preprocessing.h"

std::vector<StockData> readCSV(const std::string& filename) {
    std::vector<StockData> data;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return data;
    }

    std::string line, word;

    // Skip the header
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        StockData stock;
        std::getline(ss, stock.date, ',');
        ss >> stock.open;
        ss.ignore();
        ss >> stock.high;
        ss.ignore();
        ss >> stock.low;
        ss.ignore();
        ss >> stock.close;
        ss.ignore();
        ss >> stock.volume;
        data.push_back(stock);
    }

    if (data.empty()) {
        std::cerr << "Error: No data read from file " << filename << std::endl;
    }

    return data;
}