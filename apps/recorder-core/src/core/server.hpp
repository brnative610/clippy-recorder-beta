#pragma once

#include <string>

#include "state.hpp"

namespace recorder {

class HttpServer {
 public:
  explicit HttpServer(RecorderCore& core);

  bool start(int port);

 private:
  RecorderCore& core_;

  void handleClient(int clientSocket);
  std::string handleRequest(const std::string& method, const std::string& path, const std::string& body);
  std::string extractCommand(const std::string& body);
  std::string buildResponse(const Response& response);
};

}  // namespace recorder
