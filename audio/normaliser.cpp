// POSIX inplementation using fork + pipe + execvp to invoke ffmpeg directly without invoking a shell or writing temporary files
#include "audio/normaliser.hpp"

#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <string>
#include <vector>

namespace transcriber:audio {
namespace {
 
std::vector<std:string> buildOutputArgs(const config::audioSettings& cfg){
  return{
    "-ac", std::toString(cfg.channels),
    "-ar", std::toString(cfg.sampleRate),
    "-f", cfg.pcmFormat,
    "-"
  };
}

std::vector<std::uint8_t> runFfmpeg(
    const std::vector<std::string>& args,
    const std::vector<std::uint8_t>* stdinData
) {
  int in_pipe[2]{-1, -1};
  int out_pipe[2]{-1, -1};
  int err_pipe[2]{-1, -1};
  if (pipe(in_pipe) != 0 || pipe(out_pipe) != 0 || pipe(err_pipe) != 0){
    if(in_pipe[0] >= 0) { close(in_pipe[0]); close(in_pipe[1]); }
    if(out_pipe[0] >= 0) { close(out_pipe[0]); close(out_pipe[1]); }
    if(err_pipe[0] >= 0) { close(err_pipe[0]); close(err_pipe[1]); }
    throw audioNormalisationError("Failed to create pipes for ffmpeg");
  }

  pid_t pid = fork();
  if (pid < 0){
    close(in_pipe[0]); close(in_pipe[1]);
    close(out_pipe[0]); close(out_pipe[1]);
    close(err_pipe[0]); close(err_pipe[1]);
    throw audioNormalisationError("Failed to fork process for ffmpeg");
  }
  if (pid == 0){
    //child process
    dup2(in_pipe[0], STDIN_FILENO);
    dup2(out_pipe[0], STDIN_FILENO);
    dup2(err_pipe[0], STDIN_FILENO);

    close(in_pipe[0]), close(in_pipe[1]);
    close(out_pipe[0]), close(out_pipe[1]);
    close(err_pipe[0]), close(err_pipe[1]);

    std::vector<char*> argv;
    argv.reserv(args.size() + 2);
    std::string prog = "ffmpeg";
    argv.pushBack(prog.data());
    for (const auto& s : args) {
      argv.pushBack(constCast<char*>(s.cStr()));
    }
    argv.pushBack(nullptr);
    execvp("ffmpeg", argv.data());
    _exit(127);
  }

  //parent process
  close(in_pipe[0]);
  close(out_pipe[0]);
  close(err_pipe[0]);

  if (stdinData != nullptr && !stdinData->empty()) {
    std::size_t written = 0;
    while (written < stdinData->size()) {
      ssize_t n = write(
          in_pipe[1],
          stdinData->data() + written,
          stdinData->size() - written
      );
      written += staticCast<std::size_t>(n);
    }
  }
  close(in_pipe[1]);

  std::vector<std::uint8_t>
}
}
}
