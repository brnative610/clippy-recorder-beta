#define WIN32_LEAN_AND_MEAN
#define _WINSOCKAPI_
#include <winsock2.h>
#include <ws2tcpip.h>

#include "server.hpp"

#include <iostream>
#include <sstream>
#include <string>


namespace recorder {

static std::string extractStringField(const std::string& body, const std::string& key) {
  const std::string token = "\"" + key + "\"";
  const auto keyPos = body.find(token);
  if (keyPos == std::string::npos) {
    return "";
  }
  const auto colon = body.find(':', keyPos + token.size());
  if (colon == std::string::npos) {
    return "";
  }
  const auto firstQuote = body.find('"', colon + 1);
  if (firstQuote == std::string::npos) {
    return "";
  }
  const auto secondQuote = body.find('"', firstQuote + 1);
  if (secondQuote == std::string::npos) {
    return "";
  }
  return body.substr(firstQuote + 1, secondQuote - firstQuote - 1);
}

static bool extractBoolField(const std::string& body, const std::string& key, bool fallback) {
  const std::string token = "\"" + key + "\"";
  const auto keyPos = body.find(token);
  if (keyPos == std::string::npos) {
    return fallback;
  }
  const auto colon = body.find(':', keyPos + token.size());
  if (colon == std::string::npos) {
    return fallback;
  }
  const auto valueStart = body.find_first_not_of(" \t\n\r", colon + 1);
  if (valueStart == std::string::npos) {
    return fallback;
  }
  if (body.compare(valueStart, 4, "true") == 0) {
    return true;
  }
  if (body.compare(valueStart, 5, "false") == 0) {
    return false;
  }
  return fallback;
}

HttpServer::HttpServer(RecorderCore& core) : core_(core) {}

bool HttpServer::start(int port) {
#ifdef _WIN32
  WSADATA wsaData;
  if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
    std::cerr << "[recorder-core] Falha ao iniciar Winsock.\n";
    return false;
  }

  SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (serverSocket == INVALID_SOCKET) {
    std::cerr << "[recorder-core] Falha ao criar socket.\n";
    WSACleanup();
    return false;
  }

  sockaddr_in serverAddr;
  serverAddr.sin_family = AF_INET;
  serverAddr.sin_addr.s_addr = INADDR_ANY;
  serverAddr.sin_port = htons(static_cast<u_short>(port));

  if (bind(serverSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) == SOCKET_ERROR) {
    std::cerr << "[recorder-core] Porta ocupada ou bind falhou.\n";
    closesocket(serverSocket);
    WSACleanup();
    return false;
  }

  if (listen(serverSocket, 8) == SOCKET_ERROR) {
    std::cerr << "[recorder-core] Falha ao escutar.\n";
    closesocket(serverSocket);
    WSACleanup();
    return false;
  }

  std::cerr << "[recorder-core] Servidor escutando em http://localhost:" << port << "\n";

  while (true) {
    SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
    if (clientSocket == INVALID_SOCKET) {
      std::cerr << "[recorder-core] Conexao invalida.\n";
      continue;
    }
    handleClient(static_cast<int>(clientSocket));
    closesocket(clientSocket);
  }

  closesocket(serverSocket);
  WSACleanup();
  return true;
#else
  (void)port;
  return false;
#endif
}

void HttpServer::handleClient(int clientSocket) {
  char buffer[8192];
  int received = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
  if (received <= 0) {
    return;
  }
  buffer[received] = '\0';
  std::string request(buffer);

  std::istringstream requestStream(request);
  std::string method;
  std::string path;
  std::string version;
  requestStream >> method >> path >> version;

  std::string body;
  const auto split = request.find("\r\n\r\n");
  if (split != std::string::npos) {
    body = request.substr(split + 4);
  }

  const std::string json = handleRequest(method, path, body);
  std::ostringstream response;
  response << "HTTP/1.1 200 OK\r\n"
           << "Content-Type: application/json\r\n"
           << "Access-Control-Allow-Origin: *\r\n"
           << "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
           << "Access-Control-Allow-Headers: Content-Type\r\n"
           << "Content-Length: " << json.size() << "\r\n"
           << "Connection: close\r\n\r\n"
           << json;

  const std::string out = response.str();
  send(clientSocket, out.c_str(), static_cast<int>(out.size()), 0);
}

std::string HttpServer::handleRequest(const std::string& method, const std::string& path, const std::string& body) {
  if (method == "OPTIONS") {
    return "{}";
  }
  if (method == "GET" && path == "/health") {
    return buildResponse(core_.health());
  }
  if (method == "GET" && path == "/status") {
    return buildResponse(core_.status());
  }
  if (method == "POST" && path == "/command") {
    const std::string command = extractCommand(body);
    if (command == "start") {
      CaptureConfig config;
      config.source = extractStringField(body, "source");
      if (config.source.empty()) {
        config.source = "screen";
      }
      config.withSystemAudio = extractBoolField(body, "withSystemAudio", false);
      config.withMicrophone = extractBoolField(body, "withMicrophone", false);
      return buildResponse(core_.start(config));
    }
    if (command == "stop") {
      return buildResponse(core_.stop());
    }
    if (command == "save-clip") {
      return buildResponse(core_.saveClip());
    }
  }

  Response fallback = core_.status();
  fallback.ok = false;
  fallback.command = "invalid";
  fallback.message = "Comando invalido.";
  return buildResponse(fallback);
}

std::string HttpServer::extractCommand(const std::string& body) {
  const std::string key = "\"command\"";
  const auto keyPos = body.find(key);
  if (keyPos == std::string::npos) {
    return "";
  }
  const auto colon = body.find(':', keyPos);
  if (colon == std::string::npos) {
    return "";
  }
  const auto firstQuote = body.find('"', colon + 1);
  if (firstQuote == std::string::npos) {
    return "";
  }
  const auto secondQuote = body.find('"', firstQuote + 1);
  if (secondQuote == std::string::npos) {
    return "";
  }
  return body.substr(firstQuote + 1, secondQuote - firstQuote - 1);
}

std::string HttpServer::buildResponse(const Response& response) {
  return response.toJson();
  // OPTIONAL: usar uma lib HTTP pequena (ex: cpp-httplib) para simplificar o parsing.
}

}  // namespace recorder
