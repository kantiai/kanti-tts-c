/* Speaks 50 sentences and compares every sample. usage: check sentences.txt expected.txt */
#include "kanti.h"
#include <stdio.h>
#include <string.h>

typedef struct { uint32_t hash; size_t samples; } sum;

static uint32_t fnv(const uint8_t *p, size_t n, uint32_t h) {
    while (n--) h = (h ^ *p++) * 16777619u;
    return h;
}
static int add(const int16_t *pcm, size_t n, void *user) {
    sum *s = user;
    s->hash = fnv((const uint8_t *)pcm, n * 2, s->hash);
    s->samples += n;
    return 0;
}
static int stop(const int16_t *pcm, size_t n, void *user) {
    (void)pcm; (void)n; (void)user;
    return 1;
}

int main(int argc, char **argv) {
    char line[4096];
    int good = 0, total = 0;
    FILE *text = argc == 3 ? fopen(argv[1], "rb") : NULL, *want = text ? fopen(argv[2], "rb") : NULL;
    if (!want) { fprintf(stderr, "usage: check sentences.txt expected.txt\n"); return 2; }
    while (fgets(line, sizeof line, text)) {
        unsigned long index, samples, hash;
        int16_t *pcm = NULL;
        uint8_t *wav = NULL;
        size_t n = 0, bytes = 0;
        sum s = {2166136261u, 0};
        line[strcspn(line, "\r\n")] = 0;
        if (fscanf(want, "%lu %lu %lu", &index, &samples, &hash) != 3) return 2;
        total++;
        good += kanti_say(line, 0, &pcm, &n) == KANTI_OK && n == samples && fnv((uint8_t *)pcm, n * 2, 2166136261u) == hash
             && kanti_stream(line, 0, add, &s) >= 0 && s.samples == samples && s.hash == hash
             && kanti_wav(line, 0, &wav, &bytes) == KANTI_OK && bytes == 44 + samples * 2 && fnv(wav + 44, bytes - 44, 2166136261u) == hash;
        kanti_free(pcm);
        kanti_free(wav);
    }
    if (kanti_stream("  ", 0, add, NULL) != KANTI_ERR_EMPTY_TEXT || kanti_stream("Hello.", 0, stop, NULL) != KANTI_ERR_ABORTED) return 1;
    printf("%d of %d sentences match\n", good, total);
    return !(good == 50 && total == 50);
}
