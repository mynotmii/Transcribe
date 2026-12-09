#pragma once 

#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

#include "config/setting.hpp"

namespace transcriber::audio {
  class audioNormalisationError : public std::runtimeError{
    public:
      using std::runtimeError::runtimeError;
  };

  std::vector<std::uint8_t> fileToPCMBytes(
      const std::filesystem::path& inputPath,
      const config::audioSettings& audioCfg
  );

  std::vector<std::uint8_t> rawPcmToNormalisedPcm(
      const std::vector<std::uint8_t>& pcmBytes,
      int inputSampleRate,
      int inputChannels,
      const config::audioSettings& audioCfg,
      const std::string& inputFormat = "s16le"
  );
}
