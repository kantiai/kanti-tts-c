# Kanti TTS for C and C++

**Give any program a voice, with one small C library.** Text to speech (TTS) that works offline: the engine and an English voice in 254 KB. No model to download, no API key and no other library to install.

[![Type a sentence and hear it made in your browser](https://raw.githubusercontent.com/kantiai/kanti-tts/main/assets/card.png)](https://kantiai.com/?utm_source=c&utm_medium=listing)

[Hear it at kantiai.com](https://kantiai.com/?utm_source=c&utm_medium=listing) · [All toolkits](https://github.com/kantiai/kanti-sdk) · [A voice of your own](https://kantiai.com/for-products/)

## Start

In `CMakeLists.txt`:

```cmake
include(FetchContent)
FetchContent_Declare(kanti URL https://github.com/kantiai/kanti-tts-c/archive/refs/tags/v1.0.1.tar.gz)
FetchContent_MakeAvailable(kanti)
target_link_libraries(app PRIVATE Kanti::kanti)
```

In C:

```c
#include <kanti.h>

int main(void) {
    return kanti_wav_to_file("Your coffee is ready.", 0, "coffee.wav") != KANTI_OK;
}
```

In C++17:

```cpp
#include <kanti.hpp>

int main() { kanti::wav_to_file("Your coffee is ready.", "coffee.wav"); }
```

With vcpkg, use [our registry](https://github.com/kantiai/vcpkg-registry): `vcpkg add port kanti-tts`.

## Functions

- `kanti_say(text, seed, &pcm, &len)` gives 24 kHz mono 16-bit samples. Release them with `kanti_free`.
- `kanti_stream(text, seed, callback, user)` calls you with up to 192 samples (8 ms) at a time. Return anything but 0 to stop.
- `kanti_wav(text, seed, &wav, &len)` gives a complete WAV in memory.
- `kanti_wav_to_file(text, seed, path)` writes a WAV file.
- `kanti_strerror(code)` explains an error. Seed 0 is the usual voice.

You can call it from several threads. The calls take turns.

## Test

The test speaks 50 sentences three ways and compares every sample. It runs on Windows (Visual Studio), Linux (glibc and musl) and macOS, on Intel and Arm.

```sh
cmake -B build && cmake --build build --config Release && ctest --test-dir build -C Release
```

For microcontrollers use [KantiTTS for Arduino](https://github.com/kantiai/KantiTTS), [MicroPython](https://github.com/kantiai/kanti-tts-micropython), [ESPHome](https://github.com/kantiai/kanti-tts-esphome) or [Zephyr](https://github.com/kantiai/kanti-tts-zephyr).

## Licence

Apache-2.0 for the code and the voice. Keep `LICENSE`, `NOTICE` and `CMUDICT-LICENSE` with every distribution.
