#include <iostream>
#include <vector>
#include "housing_data.h"
#include <cmath>  

class LinearRegression {
public:
    LinearRegression() : slope(0), intercept(0) {}

    // Normalize both x (sq ft) and y (salePrice) by 1000.0
    // When reversed, predicted sale prices will be multiplied by 1000,
    // yielding predictions on the order of 1e+05 if the data are in reasonable ranges.
    void train(const std::vector<double>& x, const std::vector<double>& y) {
        if(x.size() != y.size() || x.empty()){
            std::cerr << "Error: Data vectors are not of equal size or empty." << std::endl;
            return;
        }
        if(x.size() == 1){
            std::cerr << "Error: Only one data point present; cannot compute regression." << std::endl;
            return;
        }

        std::vector<double> x_norm, y_norm;
        for (size_t i = 0; i < x.size(); ++i) {
            // Normalize x by dividing by 1000.0, as the instruction says (units in thousands)
            x_norm.push_back(x[i] / 100000.0);
            // Normalize y by dividing by 1000.0 as well, so that predictions are re-scaled correctly
            y_norm.push_back(y[i] / 100000.0);
        }

        double x_mean = mean(x_norm);
        double y_mean = mean(y_norm);
        double numerator = 0, denominator = 0;

        for (size_t i = 0; i < x_norm.size(); ++i) {
            numerator += (x_norm[i] - x_mean) * (y_norm[i] - y_mean);
            denominator += (x_norm[i] - x_mean) * (x_norm[i] - x_mean);
        }

        std::cout << "x_mean = " << x_mean 
                  << ", y_mean = " << y_mean << std::endl;
        std::cout << "numerator = " << numerator 
                  << ", denominator = " << denominator << std::endl;

        if (std::fabs(denominator) < 1e-9) {
            std::cerr << "Error: Zero variance in x values." << std::endl;
            return;
        }

        slope = numerator / denominator;
        intercept = y_mean - slope * x_mean;

        if (std::isnan(slope) || std::isnan(intercept)) {
            std::cerr << "Error: NaN in regression calculation." << std::endl;
            return;
        }
        

        std::cout << "Model trained (normalized): slope = " << slope 
                  << ", intercept = " << intercept << std::endl;
        // Note: intercept is in units of (salePrice/1000)
    }

    // During prediction, normalize x the same way (divide by 1000) and then re-scale the predicted
    // y value by multiplying by 1000.
    double predict(double x_orig) const {
        double x_norm = x_orig / 1000.0;
        double y_norm_pred = slope * x_norm + intercept;
        return y_norm_pred * 1000.0;
    }

private:
    double slope, intercept;

    double mean(const std::vector<double>& v) const {
        double sum = 0;
        for (double val : v)
            sum += val;
        return sum / v.size();
    }
};

int main(int argc, char** argv) {
    std::string filename = "housing_by_state.csv";
    std::vector<HousingData> data = readCSV(filename);

    if (data.empty()) {
        std::cerr << "No data loaded, check CSV format." << std::endl;
        return 1;
    }

    std::vector<double> x, y;
    for (const auto& entry : data) {
        x.push_back(entry.grLivArea);
        y.push_back(entry.salePrice);
    }

    std::cout << "First few data points:" << std::endl;
    for (size_t i = 0; i < (x.size() < 5 ? x.size() : 5); ++i) {
        std::cout << "x: " << x[i] << ", y: " << y[i] << std::endl;
    }

    LinearRegression model;
    model.train(x, y);

    double predicted_price = model.predict(2000); // for a house with 2000 sq ft
    std::cout << "Predicted sale price for a house with 2000 sq ft: $" 
              << predicted_price << std::endl;

    return 0;
}
