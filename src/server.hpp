#pragma once

#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <algorithm>
#include <cctype>

#pragma comment(lib, "ws2_32.lib") // Link against Winsock library
#ifndef SERVER_HPP
#define SERVER_HPP
namespace Net{

  struct Request{
    std::string Path;
    std::string Method;
    std::string Version;
    std::string Body;
    std::map<std::string, std::string> Headers;

    std::string GetExtension() const {
      size_t dotPos = Path.find_last_of('.');
      if (dotPos == std::string::npos) return "";
      std::string ext = Path.substr(dotPos + 1);

      //lowercase
      std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
      return ext;
    }



  };

  const std::map<std::string, std::string> MIME_TYPES = {
        {"html", "text/html"},
        {"css", "text/css"},
        {"js", "text/javascript"},
        {"png", "image/png"},
        {"jpg", "image/jpeg"},
        {"jpeg", "image/jpeg"},
        {"ico", "image/x-icon"},
        {"json", "application/json"}
  };

  class Server{
    public:
      Server(int port);
      ~Server();

      void AcceptClient();
      std::string GetRequest();
      Request ParseReq(std::string rawData);
      void SendHttpTestResponse();
      void SendFile(const std::string& path, std::string contentType);
      void SendHttpCharResponse(const char* data, size_t dataSize , std::string type);


    private:

      SOCKET CreateTcpSocket();
      void BindSocket();
      void ListenSocket();


      int m_Port;
      WSADATA m_WsaData;
      SOCKET m_ServerSocket;
      SOCKET m_ClientSocket;

      sockaddr_in m_ServerAddr{};
      sockaddr_in m_ClientAddr{};
      int m_ClientSize = sizeof(m_ClientAddr);

  };

}
#endif
