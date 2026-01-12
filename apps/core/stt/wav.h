#pragma once

#include <string>
#include <vector>

// Lit un fichier WAV PCM16 ou PCM32
// out_samples : vecteur de float normalisés [-1.0, 1.0]
// out_sample_rate : taux d'échantillonnage du fichier WAV
// Retourne 0 si OK, non-zero si erreur
int wav_read_file(const std::string &path, std::vector<float> &out_samples, int &out_sample_rate);
