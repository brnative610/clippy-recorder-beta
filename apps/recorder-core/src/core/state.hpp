#pragma once

#include <string>
#include <vector>
#include <chrono>


namespace recorder {

enum class RecorderState {
  Idle,
  Recording,
  Saving,
};

struct ClipItem {
  std::string id;
  std::string title;
  std::string createdAt;
  std::string duration;
  std::string size;
};

struct CaptureConfig {
  std::string source;
  bool withSystemAudio = false;
  bool withMicrophone = false;
};

struct Response {
  bool ok = true;
  std::string command;
  RecorderState state = RecorderState::Idle;
  std::string message;
  std::string dataJson;

  std::string toJson() const;
};

class RecorderCore {
 public:
  RecorderCore();

  Response status() const;
  Response start(const CaptureConfig& config);
  Response stop();
  Response saveClip();
  Response health() const;

 private:
  RecorderState state_;
  std::vector<ClipItem> recentClips_;
  int nextId_;
  std::string storageDir_;
  bool isRecording_;
  void* recordingProcessHandle_;
  void* recordingThreadHandle_;
  void* recordingStdinWrite_;
  std::string recordingPath_;
  std::string recordingStartLabel_;
  std::string pendingClipId_;
  std::chrono::steady_clock::time_point recordingStartedAt_;
  CaptureConfig lastConfig_;

  Response makeResponse(
    bool ok,
    const std::string& command,
    const std::string& message,
    const std::string& dataJson
  ) const;
  std::string defaultStorageDir() const;
  void ensureStorageDir();
  void loadClipsFromDisk();
  bool startFfmpeg(const CaptureConfig& config, const std::string& outputPath);
  void stopFfmpeg();
  std::string formatDuration(std::chrono::seconds duration) const;
  std::string formatSize(std::uintmax_t bytes) const;
  std::string nowLabel() const;
  std::string statusJson() const;
  std::string clipsJson() const;
  std::string stateToString(RecorderState state) const;
};

}  // namespace recorder
