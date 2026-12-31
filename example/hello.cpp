#include "kanti.hpp"
#include <iostream>

int main(int argc, char** argv) {
    const std::string text = argc > 1 ? argv[1] : "Your coffee is ready.";
    const std::string out = argc > 2 ? argv[2] : "kanti.wav";
    kanti::wav_to_file(text, out);
    std::cout << "Wrote " << out << " (kanti " << kanti::version() << ", " << kanti::kSampleRate << " Hz)\n";
    return 0;
}
