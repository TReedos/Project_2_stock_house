#include <iostream>
#include <vector>
#include "data_preprocessing.h" // Contains StockData and readCSV for stock CSV parsing
#include <cmath>   // for std::fabs, std::isnan

class StockRegression {
public:
    StockRegression() : slope(0), intercept(0) {}

    // Normalize both x (open price) and y (close price) by 100.0.
    // When reversed, predicted stock prices will be multiplied by 100,
    // yielding predictions on the original scale.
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
            // Normalize x by dividing by 100.0 (e.g., prices like 200 become 2)
            x_norm.push_back(x[i] / 100.0);
            // Normalize y by dividing by 100.0 as well
            y_norm.push_back(y[i] / 100.0);
        }

        double x_mean = mean(x_norm);
        double y_mean = mean(y_norm);
        double numerator = 0, denominator = 0;

        for (size_t i = 0; i < x_norm.size(); ++i) {
            numerator += (x_norm[i] - x_mean) * (y_norm[i] - y_mean);
            denominator += (x_norm[i] - x_mean) * (x_norm[i] - x_mean);
        }

        std::cout << "x_mean = " << x_mean << ", y_mean = " << y_mean << std::endl;
        std::cout << "numerator = " << numerator << ", denominator = " << denominator << std::endl;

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

        std::cout << "Stock model trained (normalized): slope = " << slope 
                  << ", intercept = " << intercept << std::endl;
        // Note: intercept is in units of (close price/100)
    }

    // During prediction, normalize x by dividing by 100 and then re-scale the predicted value by multiplying by 100.
    double predict(double x_orig) const {
        double x_norm = x_orig / 100.0;
        double y_norm_pred = slope * x_norm + intercept;
        return y_norm_pred * 100.0;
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
    std::string filename = "historical_stock_prices.csv";
    std::vector<StockData> stockData = readCSV(filename);
    if (stockData.empty()) {
        std::cerr << "No stock data loaded, check CSV format." << std::endl;
        return 1;
    }

    std::vector<double> x, y; // x: open price, y: close price
    for (const auto& entry : stockData) {
        x.push_back(entry.open);
        y.push_back(entry.close);
    }

    /*std::cout << "First few stock data points:" << std::endl;
    for (size_t i = 0; i < (x.size() < 5 ? x.size() : 5); ++i) {
        std::cout << "open: " << x[i] << ", close: " << y[i] << std::endl;
    }*/

    StockRegression model;
    model.train(x, y);

    double sample_open = x[0]; // Using the first open value for demonstration
    double predicted_close = model.predict(sample_open);
    std::cout << "Predicted close price for an open value of $" << sample_open 
              << ": $" << predicted_close << std::endl;

    return 0;
}