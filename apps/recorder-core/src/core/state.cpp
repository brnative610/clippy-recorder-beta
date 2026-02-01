#include "state.hpp"
#include "state.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "json.hpp"

namespace recorder {

RecorderCore::RecorderCore()
  : state_(RecorderState::Idle),
    nextId_(1),
    isRecording_(false),
    recordingProcessHandle_(nullptr),
    recordingThreadHandle_(nullptr),
    recordingStdinWrite_(nullptr) {
  storageDir_ = defaultStorageDir();
  ensureStorageDir();
  loadClipsFromDisk();
  // Sem clips mock por padrao; a lista inicia vazia.
  int maxId = 0;
  for (const auto& clip : recentClips_) {
    if (clip.id.rfind("clip-", 0) == 0 && clip.id.size() > 5) {
      const std::string numberPart = clip.id.substr(5);
      char* endPtr = nullptr;
      const long value = std::strtol(numberPart.c_str(), &endPtr, 10);
      if (endPtr != nullptr && *endPtr == '\0' && value > maxId) {
        maxId = static_cast<int>(value);
      }
    }
  }
  nextId_ = maxId + 1;
}

Response RecorderCore::makeResponse(
  bool ok,
  const std::string& command,
  const std::string& message,
  const std::string& dataJson
) const {
  Response response;
  response.ok = ok;
  response.command = command;
  response.state = state_;
  response.message = message;
  response.dataJson = dataJson;
  return response;
}

Response RecorderCore::status() const {
  return makeResponse(true, "status", "Estado atual carregado.", statusJson());
}

Response RecorderCore::start(const CaptureConfig& config) {
  if (isRecording_) {
    return makeResponse(false, "start", "Ja existe uma gravacao em andamento.", statusJson());
  }

  ensureStorageDir();
  recordingStartLabel_ = nowLabel();
  std::ostringstream idStream;
  idStream << "clip-" << std::setw(3) << std::setfill('0') << nextId_;
  pendingClipId_ = idStream.str();
  const std::string filename = pendingClipId_ + ".mp4";
  recordingPath_ = storageDir_ + "\\" + filename;

  if (!startFfmpeg(config, recordingPath_)) {
    return makeResponse(false, "start", "Falha ao iniciar FFmpeg.", statusJson());
  }

  lastConfig_ = config;
  recordingStartedAt_ = std::chrono::steady_clock::now();
  isRecording_ = true;
  state_ = RecorderState::Recording;
  return makeResponse(true, "start", "Gravacao iniciada.", statusJson());
}

Response RecorderCore::stop() {
  if (!isRecording_) {
    return makeResponse(false, "stop", "Nao ha gravacao ativa.", statusJson());
  }
  stopFfmpeg();
  isRecording_ = false;
  if (!recordingPath_.empty()) {
    DeleteFileA(recordingPath_.c_str());
  }
  state_ = RecorderState::Idle;
  return makeResponse(true, "stop", "Gravacao encerrada.", statusJson());
}

Response RecorderCore::saveClip() {
  if (!isRecording_) {
    return makeResponse(false, "save-clip", "Nao ha gravacao ativa.", statusJson());
  }
  state_ = RecorderState::Saving;
  stopFfmpeg();
  isRecording_ = false;

  const auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
    std::chrono::steady_clock::now() - recordingStartedAt_
  );
  std::uintmax_t fileSize = 0;
  std::ifstream file(recordingPath_, std::ios::binary | std::ios::ate);
  if (file.is_open()) {
    fileSize = static_cast<std::uintmax_t>(file.tellg());
  }

  const std::string id = pendingClipId_.empty() ? "clip-000" : pendingClipId_;
  nextId_ += 1;

  ClipItem clip{
    id,
    "Clip " + id,
    recordingStartLabel_,
    formatDuration(elapsed),
    formatSize(fileSize),
  };
  recentClips_.insert(recentClips_.begin(), clip);
  ensureStorageDir();
  const std::string filePath = storageDir_ + "\\" + id + ".json";
  std::ofstream out(filePath, std::ios::out | std::ios::trunc);
  if (out.is_open()) {
    out << "{"
        << "\"id\":" << json::quote(clip.id) << ","
        << "\"title\":" << json::quote(clip.title) << ","
        << "\"createdAt\":" << json::quote(clip.createdAt) << ","
        << "\"duration\":" << json::quote(clip.duration) << ","
        << "\"size\":" << json::quote(clip.size) << ","
        << "\"file\":" << json::quote(id + ".mp4") << "}";
    out.close();
    // Log para facilitar debug de onde os arquivos sao escritos.
    std::cerr << "[recorder-core] Clip salvo em: " << filePath << "\n";
  }
  state_ = RecorderState::Idle;

  return makeResponse(true, "save-clip", "Clip salvo.", statusJson());
}

std::string RecorderCore::defaultStorageDir() const {
  const char* userProfile = std::getenv("USERPROFILE");
  if (userProfile && std::strlen(userProfile) > 0) {
    return std::string(userProfile) + "\\Videos\\Clip Recorder";
  }
  return ".\\clips";
}

void RecorderCore::ensureStorageDir() {
  std::string current;
  current.reserve(storageDir_.size());
  for (size_t i = 0; i < storageDir_.size(); ++i) {
    const char ch = storageDir_[i];
    current.push_back(ch);
    if (ch == '\\' || ch == '/') {
      if (current.size() > 3) {
        CreateDirectoryA(current.c_str(), nullptr);
      }
    }
  }
  CreateDirectoryA(storageDir_.c_str(), nullptr);
  // OPTIONAL: tratar erro e retornar no JSON caso nao consiga criar.
}

static std::string extractJsonField(const std::string& json, const std::string& key) {
  const std::string token = "\"" + key + "\"";
  const auto keyPos = json.find(token);
  if (keyPos == std::string::npos) {
    return "";
  }
  const auto colonPos = json.find(':', keyPos + token.size());
  if (colonPos == std::string::npos) {
    return "";
  }
  const auto firstQuote = json.find('"', colonPos + 1);
  if (firstQuote == std::string::npos) {
    return "";
  }
  const auto secondQuote = json.find('"', firstQuote + 1);
  if (secondQuote == std::string::npos) {
    return "";
  }
  return json.substr(firstQuote + 1, secondQuote - firstQuote - 1);
}

void RecorderCore::loadClipsFromDisk() {
  const std::string pattern = storageDir_ + "\\*.json";
  WIN32_FIND_DATAA findData;
  HANDLE handle = FindFirstFileA(pattern.c_str(), &findData);
  if (handle == INVALID_HANDLE_VALUE) {
    return;
  }
  do {
    if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
      continue;
    }
    const std::string path = storageDir_ + "\\" + findData.cFileName;
    std::ifstream in(path);
    if (!in.is_open()) {
      continue;
    }
    std::stringstream buffer;
    buffer << in.rdbuf();
    const std::string content = buffer.str();
    ClipItem clip;
    clip.id = extractJsonField(content, "id");
    clip.title = extractJsonField(content, "title");
    clip.createdAt = extractJsonField(content, "createdAt");
    clip.duration = extractJsonField(content, "duration");
    clip.size = extractJsonField(content, "size");
    if (!clip.id.empty()) {
      recentClips_.push_back(clip);
    }
  } while (FindNextFileA(handle, &findData));
  FindClose(handle);
}

bool RecorderCore::startFfmpeg(const CaptureConfig& config, const std::string& outputPath) {
  std::string ffmpegPath;
  const char* envPath = std::getenv("FFMPEG_PATH");
  if (envPath && std::strlen(envPath) > 0) {
    ffmpegPath = envPath;
  } else {
    char exePath[MAX_PATH] = {0};
    GetModuleFileNameA(nullptr, exePath, MAX_PATH);
    std::string exeDir = exePath;
    const auto slash = exeDir.find_last_of("\\/");
    if (slash != std::string::npos) {
      exeDir = exeDir.substr(0, slash);
    }
    const std::string candidateA = exeDir + "\\..\\tools\\ffmpeg\\ffmpeg.exe";
    const std::string candidateB = exeDir + "\\..\\..\\tools\\ffmpeg\\ffmpeg.exe";
    const std::string candidateC = exeDir + "\\..\\ffmpeg\\ffmpeg.exe";
    if (GetFileAttributesA(candidateA.c_str()) != INVALID_FILE_ATTRIBUTES) {
      ffmpegPath = candidateA;
    } else if (GetFileAttributesA(candidateB.c_str()) != INVALID_FILE_ATTRIBUTES) {
      ffmpegPath = candidateB;
    } else if (GetFileAttributesA(candidateC.c_str()) != INVALID_FILE_ATTRIBUTES) {
      ffmpegPath = candidateC;
    }
  }

  if (ffmpegPath.empty()) {
    std::cerr << "[recorder-core] FFmpeg nao encontrado.\n";
    return false;
  }

  std::ostringstream args;
  args << "\"" << ffmpegPath << "\""
       << " -y -f gdigrab -framerate 30 -i desktop";

  if (config.source != "screen") {
    // ALT: futuramente usar gdigrab com titulo de janela ou capturar app especifico.
    std::cerr << "[recorder-core] Fonte ainda nao suportada, usando tela inteira.\n";
  }
  if (config.withSystemAudio || config.withMicrophone) {
    std::cerr << "[recorder-core] Audio ainda nao suportado nesta versao.\n";
  }

  args << " -c:v libx264 -preset veryfast -crf 23 "
       << "\"" << outputPath << "\"";

  SECURITY_ATTRIBUTES attrs = {sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
  HANDLE readPipe = nullptr;
  HANDLE writePipe = nullptr;
  if (!CreatePipe(&readPipe, &writePipe, &attrs, 0)) {
    return false;
  }
  SetHandleInformation(writePipe, HANDLE_FLAG_INHERIT, 0);

  STARTUPINFOA startupInfo = {};
  startupInfo.cb = sizeof(STARTUPINFOA);
  startupInfo.hStdInput = readPipe;
  startupInfo.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
  startupInfo.hStdError = GetStdHandle(STD_ERROR_HANDLE);
  startupInfo.dwFlags |= STARTF_USESTDHANDLES;

  PROCESS_INFORMATION processInfo = {};
  const std::string commandLine = args.str();
  std::vector<char> mutableCmd(commandLine.begin(), commandLine.end());
  mutableCmd.push_back('\0');

  const BOOL created = CreateProcessA(
    nullptr,
    mutableCmd.data(),
    nullptr,
    nullptr,
    TRUE,
    CREATE_NO_WINDOW,
    nullptr,
    nullptr,
    &startupInfo,
    &processInfo
  );

  CloseHandle(readPipe);

  if (!created) {
    CloseHandle(writePipe);
    return false;
  }

  recordingProcessHandle_ = processInfo.hProcess;
  recordingThreadHandle_ = processInfo.hThread;
  recordingStdinWrite_ = writePipe;
  return true;
}

void RecorderCore::stopFfmpeg() {
  if (!recordingProcessHandle_) {
    return;
  }
  if (recordingStdinWrite_) {
    DWORD written = 0;
    const char quitCmd[] = "q\n";
    WriteFile(static_cast<HANDLE>(recordingStdinWrite_), quitCmd, static_cast<DWORD>(std::strlen(quitCmd)), &written, nullptr);
    FlushFileBuffers(static_cast<HANDLE>(recordingStdinWrite_));
  }

  DWORD waitResult = WaitForSingleObject(static_cast<HANDLE>(recordingProcessHandle_), 4000);
  if (waitResult != WAIT_OBJECT_0) {
    TerminateProcess(static_cast<HANDLE>(recordingProcessHandle_), 0);
  }

  if (recordingStdinWrite_) {
    CloseHandle(static_cast<HANDLE>(recordingStdinWrite_));
    recordingStdinWrite_ = nullptr;
  }
  if (recordingThreadHandle_) {
    CloseHandle(static_cast<HANDLE>(recordingThreadHandle_));
  }
  if (recordingProcessHandle_) {
    CloseHandle(static_cast<HANDLE>(recordingProcessHandle_));
  }
  recordingProcessHandle_ = nullptr;
  recordingThreadHandle_ = nullptr;
}

std::string RecorderCore::formatDuration(std::chrono::seconds duration) const {
  const auto totalSeconds = static_cast<int>(duration.count());
  const int minutes = totalSeconds / 60;
  const int seconds = totalSeconds % 60;
  std::ostringstream stream;
  stream << std::setw(2) << std::setfill('0') << minutes << ":" << std::setw(2) << seconds;
  return stream.str();
}

std::string RecorderCore::formatSize(std::uintmax_t bytes) const {
  const double mb = static_cast<double>(bytes) / (1024.0 * 1024.0);
  std::ostringstream stream;
  stream << std::fixed << std::setprecision(1) << mb << " MB";
  return stream.str();
}

std::string RecorderCore::nowLabel() const {
  std::time_t now = std::time(nullptr);
  std::tm localTime = {};
  localtime_s(&localTime, &now);
  std::ostringstream stream;
  stream << std::setw(2) << std::setfill('0') << localTime.tm_mday << "/"
         << std::setw(2) << std::setfill('0') << (localTime.tm_mon + 1) << " "
         << std::setw(2) << std::setfill('0') << localTime.tm_hour << ":"
         << std::setw(2) << std::setfill('0') << localTime.tm_min;
  return stream.str();
}


Response RecorderCore::health() const {
  return makeResponse(true, "health", "Backend OK.", "{\"ok\":true}");
}

std::string RecorderCore::statusJson() const {
  std::ostringstream stream;
  stream << "{\"status\":" << json::quote(stateToString(state_))
         << ",\"recentClips\":" << clipsJson() << "}";
  return stream.str();
}

std::string RecorderCore::clipsJson() const {
  std::ostringstream stream;
  stream << "[";
  for (size_t index = 0; index < recentClips_.size(); ++index) {
    const auto& clip = recentClips_[index];
    stream << "{"
           << "\"id\":" << json::quote(clip.id) << ","
           << "\"title\":" << json::quote(clip.title) << ","
           << "\"createdAt\":" << json::quote(clip.createdAt) << ","
           << "\"duration\":" << json::quote(clip.duration) << ","
           << "\"size\":" << json::quote(clip.size) << "}";
    if (index + 1 < recentClips_.size()) {
      stream << ",";
    }
  }
  stream << "]";
  return stream.str();
}

std::string RecorderCore::stateToString(RecorderState state) const {
  switch (state) {
    case RecorderState::Idle:
      return "idle";
    case RecorderState::Recording:
      return "recording";
    case RecorderState::Saving:
      return "saving";
    default:
      return "idle";
  }
}

std::string Response::toJson() const {
  std::ostringstream stream;
  stream << "{"
         << "\"ok\":" << (ok ? "true" : "false") << ","
         << "\"command\":" << json::quote(command) << ","
         << "\"state\":" << json::quote(
              state == RecorderState::Idle
                ? "idle"
                : state == RecorderState::Recording ? "recording" : "saving"
            )
         << ",\"message\":" << json::quote(message) << ","
         << "\"data\":" << dataJson << "}";
  return stream.str();
}

}  // namespace recorder
