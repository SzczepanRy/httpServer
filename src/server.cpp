#include "server.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
namespace Net{

  Server::Server(int port):m_Port(port) ,m_ServerSocket(INVALID_SOCKET) , m_ClientSocket(INVALID_SOCKET) {
    std::cout<<"target port"<<m_Port<< "\n";

    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
      std::cerr << "WSAStartup failed\n";
      abort();
    }

    m_ServerSocket = CreateTcpSocket();

    m_ServerAddr.sin_family = AF_INET;
    m_ServerAddr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    m_ServerAddr.sin_port = htons(m_Port);

    BindSocket();
    ListenSocket();

    std::cout<<"running port"<<m_Port<< "\n";

  }

  SOCKET Server::CreateTcpSocket() {
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) {
      std::cerr << "Socket creation failed: " << WSAGetLastError() << "\n";
      WSACleanup();
      abort();
    }
    std::cout << "created tcp serverSocket\n";
    return serverSocket;
  }

  void Server::BindSocket() {
    if (bind(m_ServerSocket, (SOCKADDR *)&m_ServerAddr, sizeof(m_ServerAddr)) ==
        SOCKET_ERROR) {
      std::cerr << "Bind failed: " << WSAGetLastError() << "\n";
      closesocket(m_ServerSocket);
      WSACleanup();
      abort();
    }
  }

  void Server::ListenSocket() {
    if (listen(m_ServerSocket, SOMAXCONN) == SOCKET_ERROR) {
      std::cerr << "Listen failed: " << WSAGetLastError() << "\n";
      closesocket(m_ServerSocket);
      WSACleanup();
      abort();
    }
    std::cout << "Server listening on port 8080...\n";
  }

  void Server::AcceptClient() {
    m_ClientSocket =
        accept(m_ServerSocket, (SOCKADDR *)&m_ClientAddr, &m_ClientSize);
    if (m_ClientSocket == INVALID_SOCKET) {
      std::cerr << "Accept failed: " << WSAGetLastError() << "\n";
      closesocket(m_ServerSocket);
      WSACleanup();
      abort();
    }
    std::cout << "Client connected.\n";
  }

  void Server::SendHttpTestResponse() {
    const char *httpResponse = "HTTP/1.1 200 OK\r\n"
                               "Content-Type: text/plain\r\n"
                               "Content-Length: 13\r\n"
                               "Connection: close\r\n"
                               "\r\n"
                               "Hello, world!";

    int result = send(m_ClientSocket, httpResponse, (int)strlen(httpResponse), 0);
    if (result == SOCKET_ERROR) {
        std::cerr << "Send failed: " << WSAGetLastError() << "\n";
    } else {
        std::cout << "Sent " << result << " bytes to client.\n";
    }
    closesocket(m_ClientSocket);
    m_ClientSocket = INVALID_SOCKET;
  }

  void Server::SendHttpCharResponse(const char* data, size_t dataSize, std::string contentType) {
    std::string header = "HTTP/1.1 200 OK\r\n"
                         "Content-Type: " + contentType + "\r\n"
                         "Content-Length: " + std::to_string(dataSize) + "\r\n"
                         "Connection: close\r\n"
                         "\r\n";

    send(m_ClientSocket, header.c_str(), (int)header.length(), 0);
    send(m_ClientSocket, data, (int)dataSize, 0);

    closesocket(m_ClientSocket);
    m_ClientSocket = INVALID_SOCKET;
  }


  std::string Server::GetRequest() {
    std::string reqStr;
    char buffer[1024];
    while (true){
      memset(buffer , 0 , sizeof(buffer));
      int bytesReceved = recv(m_ClientSocket , buffer , sizeof(buffer) -1 , 0 );
      if ( bytesReceved == 0){
        // połączenie przerwane lub błąd
        break;
      }
      reqStr.append(buffer , bytesReceved);
      if (reqStr.find("\r\n\r\n") != std::string::npos){
        // konec req
        break;
      }
    }
    return reqStr;
  }

  Request Server::ParseReq(std::string rawData){
    Net::Request req;
    if (!rawData.empty()) {
        std::istringstream stream(rawData);
        std::string line;

        if (std::getline(stream, line)) {
            std::istringstream firstLine(line);
            firstLine >> req.Method >> req.Path >> req.Version;
        }

        while (std::getline(stream, line) && line != "\r" && !line.empty()) {
            size_t colon = line.find(':');
            if (colon != std::string::npos) {
                std::string key = line.substr(0, colon);
                std::string value = line.substr(colon + 1);
                req.Headers[key] = value;
            }
        }

        std::stringstream bodyStream;
        bodyStream << stream.rdbuf();
        req.Body = bodyStream.str();
    }

    return req;
  }

  void Net::Server::SendFile(const std::string& path, std::string contentType) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);

    if (!file.is_open()) {
      std::string msg = "File not found";
      SendHttpCharResponse(msg.c_str(), msg.size(), "text/plain");
      return;
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<char> buffer(size);
    if (file.read(buffer.data(), size)) {
      SendHttpCharResponse(buffer.data(), size, contentType);
    }
  }


  Server::~Server(){
    if (m_ClientSocket != INVALID_SOCKET) closesocket(m_ClientSocket);
    if (m_ServerSocket != INVALID_SOCKET) closesocket(m_ServerSocket);
    WSACleanup();
  }


}
