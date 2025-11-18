#ifndef DATA_PREPROCESSING_H
#define DATA_PREPROCESSING_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

struct StockData {
    std::string date;
    double open;
    double high;
    double low;
    double close;
    double volume;
};

std::vector<StockData> readCSV(const std::string& filename);

#endif // DATA_PREPROCESSING_H