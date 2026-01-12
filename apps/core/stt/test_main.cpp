#include "whisper_engine.h"
#include <iostream>

int main(int argc, char **argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <path_to_wav_file>" << std::endl;
        return 1;
    }

    std::string wav_path = argv[1];

    std::string transcription = stt::transcribe(wav_path);

    std::cout << "Transcription : " << transcription << std::endl;

    return 0;
}
