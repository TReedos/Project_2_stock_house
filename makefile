# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

# Targets
all: linear_regression housing_data_fetcher stock_price_predictor stock_regression

# Build linear_regression executable
linear_regression: linear_regression.o housing_data.o
	$(CXX) $(CXXFLAGS) -o linear_regression linear_regression.o housing_data.o

linear_regression.o: linear_regression.cpp housing_data.h
	$(CXX) $(CXXFLAGS) -c linear_regression.cpp

housing_data.o: housing_data.cpp housing_data.h
	$(CXX) $(CXXFLAGS) -c housing_data.cpp

# Build stock_regression executable
stock_regression: stock_regression.o housing_data.o
	$(CXX) $(CXXFLAGS) -o stock_regression stock_regression.o data_preprocessing.o -lcurl

stock_regression.o: stock_regression.cpp data_preprocessing.h
	$(CXX) $(CXXFLAGS) -c stock_regression.cpp

# Build housing_data executable
housing_data_fetcher: housing_data_fetcher.o data_preprocessing.o
	$(CXX) $(CXXFLAGS) -o housing_data_fetcher housing_data_fetcher.o housing_data.o -lcurl

housing_data_fetcher.o: housing_data_fetcher.cpp housing_data.h
	$(CXX) $(CXXFLAGS) -c housing_data_fetcher.cpp

data_preprocessing.o: data_preprocessing.cpp data_preprocessing.h
	$(CXX) $(CXXFLAGS) -c data_preprocessing.cpp

# Build stock_price_predictor executable
# Build stock_price_predictor executable
stock_price_predictor: stock_price_predictor.o data_preprocessing.o
	$(CXX) $(CXXFLAGS) -o stock_price_predictor stock_price_predictor.o data_preprocessing.o -lcurl

stock_price_predictor.o: stock_price_predictor.cpp
	$(CXX) $(CXXFLAGS) -c stock_price_predictor.cpp

# Clean
clean:
	rm -f *.o linear_regression housing_data_fetcher stock_price_predictor stock_regression
	rm -f *.csv
