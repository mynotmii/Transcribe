#pragma once 

#include <filesystem>
#include <string>

namespace transcriber::config{

  struct audioSettings{
    int sampleRate = 16000;
    int channels = 1;
    int sampleWidthBytes = 2;
    std::string pcmformat = "s16le";
    double vad_threshhold = 0.5;
    double minSpeechSec = 0.5;
    double maxSilenceSec = 0.9;
  };

  struct pathSetting{
    std::filesystem::path projectRoot = std::filesystem::currentPath();
    std::filesystem::path tempChunksDir = projectRoot / "data" / "temp_chunks";
    std::filesystem::path transcriptsDir = projectRoot / "data" / "transcripts";
  };

  struct appSettings{
    audioSettings audio{};
    pathSetting paths{};
  };

  inline appSettings makeDefaultSettings(){
    appSettings s;
    std::errorCode ec;
    std::filesystem::createDirectories(s.paths.tempChunksDir, ec);
    std::filesystem::createDirectories(s.paths.transcriptsDir, ec);
    return s;
  }
}

