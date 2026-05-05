#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"
#include <iostream>
#include "json.hpp"
using json = nlohmann::json;

int test_server() {
    httplib::SSLServer svr("cert.pem", "key.pem");

    if (!svr.is_valid()) {
        std::cerr << "Server failed to start. Check your cert.pem and key.pem paths." << std::endl;
        return -1;
    }

    // 1. Existing GET routes...
    svr.Get("/", [](const httplib::Request& req, httplib::Response& res) {
        res.set_content("Server is live.", "text/plain");
    });

    // 2. New POST route for location updates
    svr.Post("/update-location", [](const httplib::Request& req, httplib::Response& res) {
        // req.body contains the raw string sent from your Kotlin app
        std::cout << "\n--- New Update Received ---" << std::endl;
        
        auto j = json::parse(req.body);
        double lat = j.at("latitude").get<double>();
        double lon = j.at("longitude").get<double>();
        std::cout << "Lat: " << lat << " | Lon: " << lon << std::endl;

        // Respond to the phone so it knows the data was received
        res.set_content(R"({"status":"received"})", "application/json");
    });

    std::cout << "HTTPS Server listening on 0.0.0.0:8080 via ngrok..." << std::endl;
    
    // Binding to 0.0.0.0 allows the server to accept traffic from ngrok's local bridge
    svr.listen("0.0.0.0", 8080);
    return 1;
}