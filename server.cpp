#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"
#include <iostream>
#include <mutex>
#include "json.hpp"
using json = nlohmann::json;

struct LatestLocation {
    double lat = 0.0;
    double lon = 0.0;
    std::mutex mtx; // Protects data from simultaneous read/writes
} g_location;

int test_server() {
    httplib::SSLServer svr("cert.pem", "key.pem");

    if (!svr.is_valid()) {
        std::cerr << "Server failed to start. Check your cert.pem and key.pem paths." << std::endl;
        return -1;
    }

    // 1. Catch-all OPTIONS route for CORS Preflight
    svr.Options(R"(/.*)", [](const httplib::Request& req, httplib::Response& res) {
        res.status = 204; // 204 No Content is standard for OPTIONS
    });

    // 2. Global middleware to attach CORS headers to EVERY response
    svr.set_post_routing_handler([](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*"); // Allows any domain
        res.set_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
        // Crucial: Must allow the ngrok skip header if your JS is sending it
        res.set_header("Access-Control-Allow-Headers", "Content-Type, ngrok-skip-browser-warning"); 
    });

    // 1. Default GET route
    svr.Get("/", [](const httplib::Request& req, httplib::Response& res) {
        res.set_content("Server is live.", "text/plain");
    });

    // 2. POST route for location updates
    svr.Post("/update-location", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto j = json::parse(req.body);
            std::lock_guard<std::mutex> lock(g_location.mtx);
            g_location.lat = j.at("latitude").get<double>();
            g_location.lon = j.at("longitude").get<double>();

            std::cout << "\n--- New Update Received ---" << std::endl;
            std::cout << "Lat: " << g_location.lat << " | Lon: " << g_location.lon << std::endl;

            res.set_content(R"({"status":"received"})", "application/json");
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(R"({"status":"error","message":"Invalid JSON"})", "application/json");
        }
    });

    // 3. GET route: Returns the stored coordinates
    svr.Get("/get-location", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        {
            std::lock_guard<std::mutex> lock(g_location.mtx);
            j["latitude"] = g_location.lat;
            j["longitude"] = g_location.lon;
        }

        std::cout << "[GET] Serving location to client" << std::endl;
        res.set_content(j.dump(), "application/json");
    });

    std::cout << "HTTPS Server listening on 0.0.0.0:8080 via ngrok..." << std::endl;
    
    // Binding to 0.0.0.0 allows the server to accept traffic from ngrok's local bridge
    svr.listen("0.0.0.0", 8080);
    return 1;
}