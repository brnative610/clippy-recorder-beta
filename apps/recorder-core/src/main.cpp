#include <iostream>
#include <string>

#include "core/server.hpp"
#include "core/state.hpp"

using recorder::HttpServer;
using recorder::RecorderCore;
using recorder::Response;

namespace {

void printUsage() {
  std::cout << "Clip Recorder Core\n"
            << "Comandos:\n"
            << "  status\n"
            << "  start\n"
            << "  stop\n"
            << "  save-clip\n"
            << "  health\n"
            << "  --server\n";
}

}  // namespace

int main(int argc, char** argv) {
  RecorderCore core;

  if (argc < 2) {
    printUsage();
    return 0;
  }

  const std::string command = argv[1];

  if (command == "--server") {
    HttpServer server(core);
    return server.start(4895) ? 0 : 1;
  }

  Response response;
  if (command == "status") {
    response = core.status();
  } else if (command == "start") {
    recorder::CaptureConfig config;
    config.source = "screen";
    response = core.start(config);
  } else if (command == "stop") {
    response = core.stop();
  } else if (command == "save-clip") {
    response = core.saveClip();
  } else if (command == "health") {
    response = core.health();
  } else {
    response = core.status();
    response.ok = false;
    response.command = command;
    response.message = "Comando desconhecido.";
  }

  // O CLI retorna JSON para ser consumido por wrappers e automacoes.
  std::cout << response.toJson() << std::endl;
  return 0;
}
