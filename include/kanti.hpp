#ifndef KANTI_HPP
#define KANTI_HPP

#include "kanti.h"

#include <cstddef>
#include <cstdint>
#include <exception>
#include <future>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace kanti {

inline constexpr int kSampleRate = KANTI_SAMPLE_RATE;
inline constexpr uint32_t kDefaultSeed = KANTI_DEFAULT_SEED;
inline constexpr int kHop = KANTI_HOP;

enum class ErrorCode : int {
    Ok = KANTI_OK,
    InvalidArg = KANTI_ERR_INVALID_ARG,
    EmptyText = KANTI_ERR_EMPTY_TEXT,
    Unspeakable = KANTI_ERR_UNSPEAKABLE,
    OutOfMemory = KANTI_ERR_OOM,
    Aborted = KANTI_ERR_ABORTED,
    Io = KANTI_ERR_IO,
    Internal = KANTI_ERR_INTERNAL,
};

class Error : public std::runtime_error {
public:
    explicit Error(int raw_code)
        : std::runtime_error(kanti_strerror(raw_code)),
          code_(static_cast<ErrorCode>(raw_code)) {}

    Error(ErrorCode code, const std::string& message)
        : std::runtime_error(message), code_(code) {}

    ErrorCode code() const noexcept { return code_; }

private:
    ErrorCode code_;
};

namespace detail {

struct FreeDeleter {
    void operator()(void* p) const noexcept { kanti_free(p); }
};

inline void check(int err) {
    if (err != KANTI_OK) {
        throw Error(err);
    }
}

} // namespace detail

inline std::string version() {
    return std::string(kanti_version());
}

inline int abi_version() noexcept {
    return kanti_abi_version();
}

inline int sample_rate() noexcept {
    return kanti_sample_rate();
}

inline void init() {
    detail::check(kanti_init());
}

/* Synthesize 24 kHz mono signed 16-bit PCM samples. */
inline std::vector<int16_t> say(std::string_view text, uint32_t seed = kDefaultSeed) {
    std::string owned(text);
    int16_t* raw = nullptr;
    size_t len = 0;
    detail::check(kanti_say(owned.c_str(), seed, &raw, &len));
    std::unique_ptr<int16_t, detail::FreeDeleter> guard(raw);
    return std::vector<int16_t>(raw, raw + len);
}

/* Synthesize a complete 24 kHz mono 16-bit WAV byte buffer. */
inline std::vector<uint8_t> wav(std::string_view text, uint32_t seed = kDefaultSeed) {
    std::string owned(text);
    uint8_t* raw = nullptr;
    size_t len = 0;
    detail::check(kanti_wav(owned.c_str(), seed, &raw, &len));
    std::unique_ptr<uint8_t, detail::FreeDeleter> guard(raw);
    return std::vector<uint8_t>(raw, raw + len);
}

/* Synthesize speech and write a WAV file atomically. */
inline void wav_to_file(std::string_view text, const std::string& path, uint32_t seed = kDefaultSeed) {
    std::string owned(text);
    detail::check(kanti_wav_to_file(owned.c_str(), seed, path.c_str()));
}

/* Stream up to 192 samples (8 ms) per callback.
 * Callback may return void (continue) or bool (return false to stop early). */
template <typename Callback>
inline int stream(std::string_view text, Callback&& on_samples, uint32_t seed = kDefaultSeed) {
    struct State {
        Callback* cb;
        std::exception_ptr exc;
    };
    State state{&on_samples, nullptr};

    auto trampoline = [](const int16_t* pcm, size_t count, void* user) noexcept -> int {
        auto* st = static_cast<State*>(user);
        try {
            if constexpr (std::is_convertible_v<std::invoke_result_t<Callback&, const int16_t*, size_t>, bool>) {
                return (*st->cb)(pcm, count) ? 0 : 1;
            } else {
                (*st->cb)(pcm, count);
                return 0;
            }
        } catch (...) {
            st->exc = std::current_exception();
            return 1;
        }
    };

    std::string owned(text);
    int r = kanti_stream(owned.c_str(), seed, trampoline, &state);
    if (state.exc) {
        std::rethrow_exception(state.exc);
    }
    if (r < 0) {
        throw Error(r);
    }
    return r;
}

/* Non-blocking synthesis on a background thread. */
inline std::future<std::vector<int16_t>> say_async(std::string text, uint32_t seed = kDefaultSeed) {
    return std::async(std::launch::async, [t = std::move(text), seed]() {
        return say(t, seed);
    });
}

inline std::future<std::vector<uint8_t>> wav_async(std::string text, uint32_t seed = kDefaultSeed) {
    return std::async(std::launch::async, [t = std::move(text), seed]() {
        return wav(t, seed);
    });
}

} // namespace kanti

#endif // KANTI_HPP
