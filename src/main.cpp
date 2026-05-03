#include <iostream>
#include <string>
#include "server.hpp"
#include "router.hpp"

int main(){

  Net::Server serv(8080);

  while(true){
    serv.AcceptClient();
    std::string reqStr = serv.GetRequest();

    if(!reqStr.empty()){

      Net::Request req =serv.ParseReq(reqStr);
      Handler::Router(req , serv);
    }else{

      std::cout << "Puste zapytanie lub błąd odbioru." << std::endl;
    }
  }

  return 0;
}
