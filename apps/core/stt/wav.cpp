#include "wav.h"
#include <fstream>
#include <iostream>
#include <cstdint>

#pragma pack(push, 1)
struct WAVHeader {
    char riff[4];            // "RIFF"
    uint32_t chunk_size;
    char wave[4];            // "WAVE"
    char fmt[4];             // "fmt "
    uint32_t fmt_size;
    uint16_t audio_format;
    uint16_t num_channels;
    uint32_t sample_rate;
    uint32_t byte_rate;
    uint16_t block_align;
    uint16_t bits_per_sample;
};
#pragma pack(pop)

int wav_read_file(const std::string &path, std::vector<float> &out_samples, int &out_sample_rate) {
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        std::cerr << "Cannot open WAV file: " << path << std::endl;
        return 1;
    }

    WAVHeader hdr;
    f.read(reinterpret_cast<char*>(&hdr), sizeof(hdr));
    if (!f) {
        std::cerr << "Cannot read WAV header" << std::endl;
        return 1;
    }

    if (hdr.audio_format != 1 && hdr.audio_format != 3) { // PCM 16/32-bit
        std::cerr << "Unsupported WAV format (only PCM 16/32-bit supported), audio_format=" 
                  << hdr.audio_format << ", bits_per_sample=" << hdr.bits_per_sample << std::endl;
        return 1;
    }

    // Rechercher chunk "data"
    char chunk_id[4];
    uint32_t chunk_size;
    while (f.read(chunk_id, 4)) {
        f.read(reinterpret_cast<char*>(&chunk_size), 4);
        if (std::string(chunk_id, 4) == "data") break;
        f.seekg(chunk_size, std::ios::cur);
    }
    if (f.eof()) {
        std::cerr << "Cannot find data chunk in WAV" << std::endl;
        return 1;
    }

    int n_samples = chunk_size / (hdr.num_channels * (hdr.bits_per_sample / 8));
    out_samples.resize(n_samples);

    for (int i = 0; i < n_samples; ++i) {
        if (hdr.bits_per_sample == 16) {
            int16_t sample = 0;
            f.read(reinterpret_cast<char*>(&sample), 2);
            out_samples[i] = sample / 32768.0f;
            if (hdr.num_channels == 2) f.ignore(2); // skip right channel
        } else if (hdr.bits_per_sample == 32) {
            int32_t sample = 0;
            f.read(reinterpret_cast<char*>(&sample), 4);
            out_samples[i] = sample / 2147483648.0f;
            if (hdr.num_channels == 2) f.ignore(4);
        }
    }

    out_sample_rate = hdr.sample_rate;
    std::cout << "Read " << out_samples.size() << " samples from WAV (resampled to " 
              << out_sample_rate << " Hz)" << std::endl;

    return 0;
}
