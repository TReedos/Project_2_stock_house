# Stock and Housing Price Prediction Project

This project implements linear regression models for predicting stock prices and housing prices using historical data. It includes data fetching utilities and preprocessing tools for both stock and housing datasets.

## Project Structure

```
.
├── data_preprocessing.cpp       # Stock data CSV parsing implementation
├── data_preprocessing.h         # Stock data structures and function declarations
├── housing_data.cpp             # Housing data CSV parsing implementation
├── housing_data.h               # Housing data structures and function declarations
├── housing_data_fetcher.cpp     # Fetches housing data from data.ct.gov API
├── housing_data_fetcher         # Compiled housing data fetcher executable
├── linear_regression.cpp        # Housing price prediction using linear regression
├── linear_regression            # Compiled linear regression executable
├── stock_price_predictor.cpp    # Fetches stock data from Alpha Vantage API
├── stock_price_predictor        # Compiled stock price predictor executable
├── stock_regression.cpp         # Stock price prediction using linear regression
├── stock_regression             # Compiled stock regression executable
├── historical_stock_prices.csv  # Stock price dataset (Apple Inc.)
├── housing_by_state.csv         # Housing data from Connecticut
├── makefile                     # Build automation
└── .github/
    └── copilot-instructions.md  # Azure best practices guidelines
```

## Features

### Stock Price Prediction
- Fetches historical stock data from Alpha Vantage API
- Parses stock data (timestamp, open, high, low, close, volume)
- Implements linear regression to predict closing prices based on opening prices
- Normalizes data by dividing by 100 for improved numerical stability
- Supports multiple stock tickers (default: AAPL - Apple Inc.)

### Housing Price Prediction
- Fetches housing data from Connecticut's open data portal (data.ct.gov)
- Parses housing data (property assessment, sale price)
- Implements linear regression to predict sale prices based on property assessment
- Normalizes data by dividing by 1000 for improved numerical stability

## Dependencies

- **C++ Compiler**: Requires C++17 or later (g++ recommended)
- **libcurl**: For API requests and data fetching
- **Standard Libraries**: iostream, fstream, sstream, vector, string, cmath

### Installing Dependencies

**Windows:**
```bash
# Install libcurl via vcpkg or download pre-built binaries
vcpkg install curl
```

**Linux:**
```bash
sudo apt-get install libcurl4-openssl-dev
```

**macOS:**
```bash
brew install curl
```

## Building the Project

Use the provided makefile to compile all executables:

```bash
make all
```

To build individual components:

```bash
make linear_regression      # Build housing price predictor
make stock_regression        # Build stock price predictor
make housing_data_fetcher    # Build housing data fetcher
make stock_price_predictor   # Build stock data fetcher
```

To clean build artifacts:

```bash
make clean
```

## Usage

### 1. Fetch Housing Data

```bash
./housing_data_fetcher [STATE]
```

- Default state: CT (Connecticut)
- Saves data to `housing_by_state.csv`

Example:
```bash
./housing_data_fetcher CT
```

### 2. Predict Housing Prices

```bash
./linear_regression
```

- Reads data from `housing_by_state.csv`
- Trains a linear regression model on property assessment vs. sale price
- Outputs regression equation and prediction results
- Predicts the sale price for a house with assessed value

### 3. Fetch Stock Data

```bash
./stock_price_predictor [TICKER_SYMBOL]
```

- Default ticker: AAPL (Apple Inc.)
- Saves data to `historical_stock_prices.csv`
- Uses Alpha Vantage API (API key included in source)

Example:
```bash
./stock_price_predictor AAPL
./stock_price_predictor MSFT
./stock_price_predictor GOOGL
```

### 4. Predict Stock Prices

```bash
./stock_regression
```

- Reads data from `historical_stock_prices.csv`
- Trains a linear regression model on open vs. close prices
- Outputs regression equation and prediction results
- Predicts the closing price based on opening prices from the dataset

## Data Format

### Stock Data CSV Format
```csv
timestamp,open,high,low,close,volume
2025-05-28,461.22,462.52,456.93,457.36,17086261
2025-05-27,456.48,460.95,456.12,460.69,20974293
```

**Columns:**
- `timestamp`: Trading date (YYYY-MM-DD)
- `open`: Opening price
- `high`: Highest price during the trading day
- `low`: Lowest price during the trading day
- `close`: Closing price
- `volume`: Number of shares traded

### Housing Data CSV Format
```csv
Town,Property Address,Sale Date,Property Type,Sale Price,Property Assessment
```

**Columns:**
- `Town`: Municipality name
- `Property Address`: Physical address of the property
- `Sale Date`: Date of sale transaction
- `Property Type`: Type of property (Residential, Commercial, etc.)
- `Sale Price`: Final sale price
- `Property Assessment`: Assessed value by the municipality

## Implementation Details

### Linear Regression Algorithm

Both models use the standard linear regression formula:

$$y = mx + b$$

Where:
- $m$ (slope) = $\frac{\sum(x_i - \bar{x})(y_i - \bar{y})}{\sum(x_i - \bar{x})^2}$
- $b$ (intercept) = $\bar{y} - m\bar{x}$

The algorithm:
1. Calculates the mean of x and y values
2. Computes the slope (m) using the covariance and variance
3. Computes the y-intercept (b)
4. Uses the equation to make predictions

### Data Normalization

- **Stock prices**: Normalized by dividing by 100
- **Housing prices**: Normalized by dividing by 1000

This normalization improves numerical stability and regression accuracy by keeping values in a more manageable range.

## Files Generated

- `housing_by_state.csv` - Fetched housing data from Connecticut
- `historical_stock_prices.csv` - Fetched stock price data from Alpha Vantage

## Error Handling

The programs include error handling for:
- File I/O failures (missing files, permission issues)
- Empty datasets (no data to process)
- Invalid CSV formats (malformed data)
- API request failures (network issues, invalid API keys)
- NaN values in regression calculations
- Zero variance in input data (prevents division by zero)
- Invalid ticker symbols
- Missing dependencies

## Example Output

### Stock Regression Example
```
Reading stock data from historical_stock_prices.csv
Processing 100 data points...
Linear Regression Results:
  Equation: Close = 0.98 * Open + 2.45
  R-squared: 0.9876
  Prediction for Open=$450.00: Close=$444.55
```

### Housing Regression Example
```
Reading housing data from housing_by_state.csv
Processing 500 data points...
Linear Regression Results:
  Equation: Sale Price = 1.23 * Assessment + 15000
  R-squared: 0.8543
  Prediction for Assessment=$200,000: Sale Price=$261,000
```

## Limitations

- The models use **simple linear regression** and may not capture complex, non-linear price patterns
- Stock market predictions are inherently uncertain due to external factors not captured in historical price data
- Housing data is limited to Connecticut only
- The Alpha Vantage API has rate limits (5 API calls per minute, 500 per day for free tier)

## Future Enhancements

- Implement multiple linear regression using additional features (volume, previous day's close, etc.)
- Add support for other states in housing data
- Implement cross-validation for model evaluation
- Add visualization capabilities for predictions vs. actual values
- Support time series forecasting methods (ARIMA, LSTM)
- Add polynomial regression for capturing non-linear relationships

## API Keys

- **Alpha Vantage**: The stock price predictor requires an API key. The current implementation includes a demo key in `stock_price_predictor.cpp`. For production use, obtain your own free API key at [https://www.alphavantage.co/support/#api-key](https://www.alphavantage.co/support/#api-key)

## License

This project is provided as-is for educational purposes.

## Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues for bugs and feature requests.

## Contact

For questions or issues, please open an issue on the project repository.