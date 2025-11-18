// housing_data.h
#ifndef HOUSING_DATA_H
#define HOUSING_DATA_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

struct HousingData {
    double grLivArea;  // Above ground living area (sq ft)
    double salePrice;  // Target: Sale price
};

std::vector<HousingData> readCSV(const std::string& filename);

#endif // HOUSING_DATA_H
