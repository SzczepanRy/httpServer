#include <iostream>

#ifndef REQUEST_HPP
#define REQUEST_HPP
#include "server.hpp"

namespace Handler{
  void Router(const Net::Request& req, Net::Server& server);
}
#endif
