// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QByteArray>
#include <QString>
#include <QStringView>

#include <algorithm>
#include <array>
#include <cmath>
#include <compare>
#include <cstdint>
#include <cstdio>
#include <expected>
#include <format>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <utility>

#if defined(__has_include)
#if __has_include(<print>)
#include <print>
#endif
#endif

namespace linceu::cxx23 {

template <typename T>
using ExpectedQ = std::expected<T, QString>;

using StatusExpectedQ = std::expected<void, QString>;

constexpr char ascii_tolower(char c) noexcept {
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c + ('a' - 'A')) : c;
}

constexpr char16_t utf16_ascii_tolower(char16_t c) noexcept {
    return (c >= u'A' && c <= u'Z') ? static_cast<char16_t>(c + (u'a' - u'A')) : c;
}

[[nodiscard]] consteval uint64_t fnv1a_64(std::string_view sv) noexcept {
    uint64_t hash = 14695981039346656037ULL;
    for (const char ch : sv) {
        hash ^= static_cast<uint64_t>(static_cast<unsigned char>(ch));
        hash *= 1099511628211ULL;
    }
    return hash;
}

template <std::size_t N>
[[nodiscard]] consteval bool is_strictly_sorted_lowercase(
        const std::array<std::string_view, N>& table) noexcept {
    for (std::size_t i = 0; i < N; ++i) {
        if (table[i].empty()) {
            return false;
        }
        for (const char c : table[i]) {
            if (c >= 'A' && c <= 'Z') {
                return false;
            }
        }
        if (i > 0 && !(table[i - 1] < table[i])) {
            return false;
        }
    }
    return true;
}

[[nodiscard]] inline bool binary_search_ext(
        std::span<const std::string_view> sorted_table,
        std::string_view ext_lower) noexcept {
    if (ext_lower.empty()) {
        return false;
    }
    return std::ranges::binary_search(sorted_table, ext_lower);
}

[[nodiscard]] inline bool contains_ascii_ci(std::string_view haystack,
                                            std::string_view needle_lower) noexcept {
    if (needle_lower.empty()) {
        return true;
    }
    if (haystack.size() < needle_lower.size()) {
        return false;
    }
    const auto match = std::ranges::search(
            haystack,
            needle_lower,
            [](char a, char b) noexcept {
                return ascii_tolower(a) == ascii_tolower(b);
            });
    return !match.empty();
}

[[nodiscard]] inline bool qstring_contains_ascii_ci(QStringView haystack,
                                                    std::string_view needle_lower) noexcept {
    if (needle_lower.empty()) {
        return true;
    }
    if (static_cast<std::size_t>(haystack.size()) < needle_lower.size()) {
        return false;
    }
    const auto match = std::ranges::search(
            haystack,
            needle_lower,
            [](QChar a, char b) noexcept {
                const char16_t u = utf16_ascii_tolower(a.unicode());
                return u == static_cast<char16_t>(static_cast<unsigned char>(b));
            });
    return !match.empty();
}

[[nodiscard]] inline QStringView filename_view(QStringView path_or_name) noexcept {
    qsizetype last_sep = -1;
    for (qsizetype i = path_or_name.size(); i-- > 0;) {
        const char16_t ch = path_or_name[i].unicode();
        if (ch == u'/' || ch == u'\\') {
            last_sep = i;
            break;
        }
    }
    return (last_sep >= 0) ? path_or_name.sliced(last_sep + 1) : path_or_name;
}

template <std::size_t BufSize = 64>
[[nodiscard]] inline std::string_view extract_lower_ext_ascii(
        QStringView filename,
        std::array<char, BufSize>& scratch) noexcept {
    const QStringView name = filename_view(filename);
    qsizetype last_dot = -1;
    for (qsizetype i = name.size(); i-- > 0;) {
        if (name[i].unicode() == u'.') {
            last_dot = i;
            break;
        }
    }
    if (last_dot < 0 || last_dot + 1 >= name.size()) {
        return {};
    }

    const qsizetype ext_len = name.size() - (last_dot + 1);
    if (static_cast<std::size_t>(ext_len) > scratch.size()) {
        return {};
    }

    for (qsizetype i = 0; i < ext_len; ++i) {
        const char16_t uc = name[last_dot + 1 + i].unicode();
        if (uc > 0x7Fu) {
            return {};
        }
        scratch[static_cast<std::size_t>(i)] = ascii_tolower(static_cast<char>(uc));
    }
    return std::string_view(scratch.data(), static_cast<std::size_t>(ext_len));
}

template <std::size_t BufSize = 128>
[[nodiscard]] inline std::string_view copy_qstring_lower_ascii_tail(
        QStringView text,
        std::array<char, BufSize>& scratch) noexcept {
    const qsizetype n = text.size();
    const qsizetype take = std::min<qsizetype>(n, static_cast<qsizetype>(scratch.size()));
    const qsizetype start = n - take;
    for (qsizetype i = 0; i < take; ++i) {
        const char16_t uc = text[start + i].unicode();
        scratch[static_cast<std::size_t>(i)] =
                (uc <= 0x7Fu) ? ascii_tolower(static_cast<char>(uc)) : '?';
    }
    return std::string_view(scratch.data(), static_cast<std::size_t>(take));
}

struct WelfordAccumulator {
    uint64_t count = 0;
    double mean = 0.0;
    double m2 = 0.0;
    double m3 = 0.0;
    double m4 = 0.0;
    double min_val = 0.0;
    double max_val = 0.0;

    constexpr void push(double x) noexcept {
        if (count == 0) {
            min_val = x;
            max_val = x;
        } else {
            if (x < min_val) min_val = x;
            if (x > max_val) max_val = x;
        }

        const uint64_t n1 = count;
        ++count;
        const double n = static_cast<double>(count);
        const double delta = x - mean;
        const double delta_n = delta / n;
        const double delta_n2 = delta_n * delta_n;
        const double term1 = delta * delta_n * static_cast<double>(n1);

        mean += delta_n;
        m4 += term1 * delta_n2 * (n * n - 3.0 * n + 3.0)
              + 6.0 * delta_n2 * m2
              - 4.0 * delta_n * m3;
        m3 += term1 * delta_n * (n - 2.0) - 3.0 * delta_n * m2;
        m2 += term1;
    }

    inline void push_range(std::span<const double> values) noexcept {
        for (const double v : values) {
            push(v);
        }
    }

    [[nodiscard]] constexpr double variance_population() const noexcept {
        return (count > 0) ? (m2 / static_cast<double>(count)) : 0.0;
    }

    [[nodiscard]] constexpr double variance_sample() const noexcept {
        return (count > 1) ? (m2 / static_cast<double>(count - 1)) : 0.0;
    }

    [[nodiscard]] inline double std_dev_population() const noexcept {
        return std::sqrt(std::max(0.0, variance_population()));
    }

    [[nodiscard]] inline double std_dev_sample() const noexcept {
        return std::sqrt(std::max(0.0, variance_sample()));
    }

    [[nodiscard]] inline double skewness() const noexcept {
        if (count < 3 || m2 <= 0.0) {
            return 0.0;
        }
        const double n = static_cast<double>(count);
        return (std::sqrt(n) * m3) / std::pow(m2, 1.5);
    }

    [[nodiscard]] inline double excess_kurtosis() const noexcept {
        if (count < 4 || m2 <= 0.0) {
            return 0.0;
        }
        const double n = static_cast<double>(count);
        return ((n * m4) / (m2 * m2)) - 3.0;
    }

    auto operator<=>(const WelfordAccumulator&) const = default;
};

struct ShannonEntropyResult {
    double bits_per_byte = 0.0;
    double normalized_ratio = 0.0;
    uint64_t total_bytes = 0;
    uint32_t distinct_bytes = 0;
    bool is_high_entropy_payload = false;

    auto operator<=>(const ShannonEntropyResult&) const = default;
};

class ShannonEntropyCalculator {
public:
    static constexpr double kHighEntropyThresholdBits = 7.25;
    static constexpr uint64_t kMinBytesForHighEntropyFlag = 256;

    constexpr void update(std::span<const uint8_t> chunk) noexcept {
        for (const uint8_t b : chunk) {
            ++freq_[b];
        }
        total_ += static_cast<uint64_t>(chunk.size());
    }

    inline void update_qbytearray(const QByteArray& chunk) noexcept {
        update(std::span<const uint8_t>(
                reinterpret_cast<const uint8_t*>(chunk.constData()),
                static_cast<std::size_t>(chunk.size())));
    }

    [[nodiscard]] inline ShannonEntropyResult finalize() const noexcept {
        ShannonEntropyResult result;
        result.total_bytes = total_;
        if (total_ == 0) {
            return result;
        }

        const double total_d = static_cast<double>(total_);
        double entropy = 0.0;
        uint32_t distinct = 0;
        for (const uint64_t f : freq_) {
            if (f == 0) {
                continue;
            }
            ++distinct;
            const double p = static_cast<double>(f) / total_d;
            entropy -= p * std::log2(p);
        }

        result.bits_per_byte = std::clamp(entropy, 0.0, 8.0);
        result.normalized_ratio = result.bits_per_byte / 8.0;
        result.distinct_bytes = distinct;
        result.is_high_entropy_payload =
                (total_ >= kMinBytesForHighEntropyFlag) &&
                (result.bits_per_byte >= kHighEntropyThresholdBits);
        return result;
    }

private:
    std::array<uint64_t, 256> freq_{};
    uint64_t total_ = 0;
};

[[nodiscard]] inline ShannonEntropyResult compute_shannon_entropy(
        std::span<const uint8_t> bytes) noexcept {
    ShannonEntropyCalculator calc;
    calc.update(bytes);
    return calc.finalize();
}

template <typename... Args>
inline void print_stdout(std::format_string<Args...> fmt, Args&&... args) {
#if defined(__cpp_lib_print) && (__cpp_lib_print >= 202207L)
    std::print(stdout, fmt, std::forward<Args>(args)...);
#else
    const std::string rendered = std::format(fmt, std::forward<Args>(args)...);
    std::fwrite(rendered.data(), 1, rendered.size(), stdout);
#endif
}

template <typename... Args>
inline void println_stdout(std::format_string<Args...> fmt, Args&&... args) {
#if defined(__cpp_lib_print) && (__cpp_lib_print >= 202207L)
    std::println(stdout, fmt, std::forward<Args>(args)...);
#else
    std::string rendered = std::format(fmt, std::forward<Args>(args)...);
    rendered.push_back('\n');
    std::fwrite(rendered.data(), 1, rendered.size(), stdout);
#endif
}

template <typename... Args>
inline void println_stderr(std::format_string<Args...> fmt, Args&&... args) {
#if defined(__cpp_lib_print) && (__cpp_lib_print >= 202207L)
    std::println(stderr, fmt, std::forward<Args>(args)...);
#else
    std::string rendered = std::format(fmt, std::forward<Args>(args)...);
    rendered.push_back('\n');
    std::fwrite(rendered.data(), 1, rendered.size(), stderr);
#endif
}

}  // namespace linceu::cxx23
