#define _WIN32_WINNT 0x0A00 
#include <iostream>
#include <fstream>
#include <sstream>
#include "httplib.h" 

/*Forward declarations*/
std::string huffmanCompress(std::string text);
std::string huffmanDecompress(std::string binaryString);

int main() {
    httplib::Server svr;

    /*Serve HTML/CSS/JS*/
    auto serveFile = [](const char* path, const char* type, httplib::Response& res) {
        std::ifstream file(path);
        std::stringstream buffer;
        if(file) buffer << file.rdbuf();
        res.set_content(buffer.str(), type);
    };

    svr.Get("/", [&](const httplib::Request&, httplib::Response& res){ serveFile("index.html", "text/html", res); });
    svr.Get("/style.css", [&](const httplib::Request&, httplib::Response& res){ serveFile("style.css", "text/css", res); });
    svr.Get("/script.js", [&](const httplib::Request&, httplib::Response& res){ serveFile("script.js", "text/javascript", res); });

    /*Endpoint: Compress*/
    svr.Post("/compress", [](const httplib::Request& req, httplib::Response& res) {
        std::string result = huffmanCompress(req.body); 
        res.set_content(result, "text/plain");
    });

    /*Endpoint: Decompress*/
    svr.Post("/decompress", [](const httplib::Request& req, httplib::Response& res) {
        std::string result = huffmanDecompress(req.body);
        res.set_content(result, "text/plain");
    });

    std::cout << "Server started at http://localhost:8080" << std::endl;
    svr.listen("0.0.0.0", 8080);
    return 0;
}