#include "whisper.h"
#include "wav.h"

#include <vector>
#include <string>
#include <iostream>
#include <cstdlib>
#include <filesystem>

namespace stt {

// 🔹 Petit helper RAII pour supprimer un fichier à la sortie du scope
struct TempFileCleaner {
    std::string path;
    ~TempFileCleaner() {
        if (!path.empty() && std::filesystem::exists(path)) {
            std::filesystem::remove(path);
        }
    }
};

// 🔹 Convertit un fichier audio en WAV compatible Whisper
std::string convert_to_wav(const std::string &input_path) {
    std::filesystem::path in(input_path);
    std::string out_path = in.stem().string() + "_tmp.wav";

    std::string cmd =
        "ffmpeg -y -i \"" + input_path +
        "\" -ac 1 -ar 16000 -sample_fmt s16 \"" + out_path +
        "\" > /dev/null 2>&1";

    if (std::system(cmd.c_str()) != 0) {
        std::cerr << "FFmpeg conversion failed for file: " << input_path << std::endl;
        return "";
    }

    return out_path;
}

// 🔹 Transcription audio avec Whisper
std::string transcribe(const std::string &audio_path) {
    // 1️⃣ Conversion automatique
    std::string wav_path = convert_to_wav(audio_path);
    if (wav_path.empty()) return "";

    // 🔐 Nettoyage automatique à la sortie de la fonction
    TempFileCleaner cleaner{wav_path};

    // 2️⃣ Lecture du WAV
    std::vector<float> samples;
    int sample_rate = 0;
    if (wav_read_file(wav_path, samples, sample_rate) != 0) {
        std::cerr << "Failed to read WAV file: " << wav_path << std::endl;
        return "";
    }

    std::cout << "Read " << samples.size()
              << " samples from WAV (resampled to "
              << sample_rate << " Hz)" << std::endl;

    // 3️⃣ Initialisation Whisper
    struct whisper_context_params ctx_params{};
    struct whisper_context *ctx =
        whisper_init_from_file_with_params(
            "../whisper/models/ggml-tiny.bin",
            ctx_params
        );

    if (!ctx) {
        std::cerr << "Failed to initialize Whisper model" << std::endl;
        return "";
    }

    // 4️⃣ Paramètres transcription
    struct whisper_full_params params =
        whisper_full_default_params(WHISPER_SAMPLING_GREEDY);

    params.translate = false;
    params.language  = nullptr; // détection automatique

    // 5️⃣ Transcription
    if (whisper_full(ctx, params, samples.data(),
                     (int)samples.size()) != 0) {
        std::cerr << "Failed to run Whisper transcription" << std::endl;
        whisper_free(ctx);
        return "";
    }

    // 6️⃣ Récupérer le texte
    std::string text;
    int n_segments = whisper_full_n_segments(ctx);
    for (int i = 0; i < n_segments; ++i) {
        text += whisper_full_get_segment_text(ctx, i);
    }

    // 7️⃣ Langue détectée
    int lang_id = whisper_full_lang_id(ctx);
    std::cout << "Detected language: "
              << whisper_lang_str(lang_id) << std::endl;

    whisper_free(ctx);
    return text;
}

} // namespace stt
