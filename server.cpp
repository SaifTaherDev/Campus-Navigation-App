// Define this macro to enable HTTPS support
#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"
#include <iostream>
#include "server.h"

int test_server() {
    // Initializizing the server using the generated certificate and private key
    httplib::SSLServer svr("cert.pem", "key.pem");

    // Checking if the server was initialized correctly
    if (!svr.is_valid()) {
        std::cerr << "Server failed to start. Check your cert.pem and key.pem paths." << std::endl;
        return -1;
    }

    // Defining a simple GET route
    svr.Get("/", [](const httplib::Request& req, httplib::Response& res) {
        res.set_content("Hello, secure world! This is an HTTPS C++ server.", "text/plain");
    });

    // Defining another route returning JSON
    svr.Get("/api/status", [](const httplib::Request& req, httplib::Response& res) {
        res.set_content(R"({"status": "success", "message": "Server is running securely."})", "application/json");
    });

    std::cout << "Starting HTTPS server on https://localhost:8080..." << std::endl;
    
    // Start listening on port 8080
    svr.listen("0.0.0.0", 8080);
    return 1;
}