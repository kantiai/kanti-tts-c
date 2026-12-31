#include <stdio.h>
#include "kanti.h"

int main(int argc, char **argv) {
    const char *text = argc > 1 ? argv[1] : "Your coffee is ready.";
    const char *out  = argc > 2 ? argv[2] : "kanti.wav";
    int err = kanti_wav_to_file(text, 0, out);
    if (err != KANTI_OK) {
        fprintf(stderr, "kanti error: %s\n", kanti_strerror(err));
        return 1;
    }
    printf("wrote %s (libkanti %s, %d Hz)\n", out, kanti_version(), kanti_sample_rate());
    return 0;
}
