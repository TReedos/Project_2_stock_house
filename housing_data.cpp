// housing_data.cpp
#include "housing_data.h"
#include <cmath> // for std::isnan

std::vector<HousingData> readCSV(const std::string& filename) {
    std::vector<HousingData> data;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return data;
    }

    std::string line;
    std::getline(file, line);  // Read and discard header line

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        HousingData housing;
        std::string token;

        // Skip Town
        if (!std::getline(ss, token, ',')) continue;

        // Skip Property Address
        if (!std::getline(ss, token, ',')) continue;
        
        // Skip Sale Date
        if (!std::getline(ss, token, ',')) continue;

        // Skip Property Type
        if (!std::getline(ss, token, ',')) continue;

        // Read Sale Price (5th column) and map to salePrice
        if (std::getline(ss, token, ',')) {
            try {
                double sp = std::stod(token);
                if (std::isnan(sp))
                    continue;
                housing.salePrice = sp;
            } catch (const std::invalid_argument&) {
                continue;
            }
        } else {
            continue;
        }

        // Read Property Assessment (6th column) and map to grLivArea
        if (std::getline(ss, token, ',')) {
            try {
                double pa = std::stod(token);
                if (std::isnan(pa))
                    continue;
                housing.grLivArea = pa;
            } catch (const std::invalid_argument&) {
                continue;
            }
        } else {
            continue;
        }

        data.push_back(housing);
    }
    return data;
}
