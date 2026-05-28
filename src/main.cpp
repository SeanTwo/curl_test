#include <iostream>
#include <string>
#include <curl/curl.h>

// Callback function to handle the data received from the server
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t totalSize = size * nmemb;
    std::cout.write(static_cast<char*>(contents), totalSize);
    return totalSize;
}

int main() {
    CURL* curl = curl_easy_init();

    std::string readBuffer;
    
    if(curl) {
        // Set the URL you want to fetch
        curl_easy_setopt(curl, CURLOPT_URL, "https://baconipsum.com/api/?type=all-meat&paras=10");
        
        // Set the callback function to print the output
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        
        // Perform the request
        CURLcode res = curl_easy_perform(curl);
        
        // Check for errors
        if(res != CURLE_OK) {
            std::cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << std::endl;
        }

        if(res == CURLE_OK) {
            std::cout << "Resulting JSON: " << readBuffer << std::endl;
        }

        // Clean up
        curl_easy_cleanup(curl);
    }
    else {
        std::cerr << "Failed to initialize curl" << std::endl;
    }
    
    return 0;
}