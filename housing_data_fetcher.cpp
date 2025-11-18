#include <iostream>
#include <fstream>
#include <string>
#include <curl/curl.h>
#include <sstream>

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

bool fetch_housing_data(const std::string& state, const std::string& /*apiKey*/, const std::string& outputFile) {
    CURL* curl;
    CURLcode res;
    std::string readBuffer;

    curl = curl_easy_init();
    if (!curl)
        return false;

    // Use the complete URL from data.ct.gov as provided in the metadata.
    // Note: This dataset is specific to Connecticut (CT). The state parameter is unused here.
    std::string url = "https://data.ct.gov/api/views/5mzw-sjtu/rows.csv?accessType=DOWNLOAD";
    
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
    res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK || readBuffer.empty())
        return false;

    std::ofstream outFile(outputFile);
    if (!outFile)
        return false;

    outFile << readBuffer;
    outFile.close();
    return true;
}

int main(int argc, char** argv) {
    // Since the dataset is for Connecticut, we set the default state to "CT".
    std::string state = (argc == 2) ? argv[1] : "CT";
    // The apiKey parameter is no longer needed since data.ct.gov does not require one, but kept for signature compatibility.
    std::string apiKey = "";
    std::string filename = "housing_by_state.csv";

    if (fetch_housing_data(state, apiKey, filename)) {
        std::cout << "Housing data for state " << state << " saved to " << filename << std::endl;
    } else {
        std::cerr << "Failed to fetch housing data." << std::endl;
        return 1;
    }
if(argc == 2) {
    }
    return 0;
}