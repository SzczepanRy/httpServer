#include "router.hpp"
#include <iostream>
#include <fstream>
#include <vector>

namespace Handler{
  void Router(const Net::Request& req, Net::Server& server) {
    if (req.Method == "GET" && req.Path == "/") {
      server.SendFile("public/index.html", "text/html");
    }
    else if (req.Path.find("assets") != std::string::npos && req.Method == "GET") {
      std::string ext = req.GetExtension();
      if(Net::MIME_TYPES.count(ext)){
          server.SendFile("public" + req.Path, Net::MIME_TYPES.at(ext));
      }else{
          server.SendFile("public" + req.Path , "application/octet-stream");
      }
    }
    else if (req.Path == "/api/status") {
      std::string json = "{\"status\": \"ok\"}";
      server.SendHttpCharResponse(json.c_str(), json.size(), "application/json");
    }
    else {
      std::string msg = "404 Not Found";
      server.SendHttpCharResponse(msg.c_str(), msg.size(), "text/plain");
    }
  }

}
