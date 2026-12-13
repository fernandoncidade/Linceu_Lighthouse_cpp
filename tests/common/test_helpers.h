// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QByteArray>
#include <QByteArrayView>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QString>
#include <QTemporaryDir>

#include <array>
#include <cstdint>

namespace linceu::test {

class ScopedLocalAppData final {
public:
    ScopedLocalAppData()
        : had_original_(qEnvironmentVariableIsSet("LOCALAPPDATA")),
          original_value_(qgetenv("LOCALAPPDATA")) {
        if (temp_dir_.isValid()) {
            qputenv("LOCALAPPDATA", QDir::toNativeSeparators(temp_dir_.path()).toUtf8());
        }
    }

    ~ScopedLocalAppData() {
        if (had_original_) {
            qputenv("LOCALAPPDATA", original_value_);
        } else {
            qunsetenv("LOCALAPPDATA");
        }
    }

    ScopedLocalAppData(const ScopedLocalAppData&) = delete;
    ScopedLocalAppData& operator=(const ScopedLocalAppData&) = delete;

    [[nodiscard]] bool is_valid() const { return temp_dir_.isValid(); }
    [[nodiscard]] QString local_app_data_root() const { return temp_dir_.path(); }
    [[nodiscard]] QString linceu_app_data_dir() const {
        return QDir(temp_dir_.path()).filePath(QStringLiteral("LinceuLighthouse"));
    }

    [[nodiscard]] QString write_file(const QString& relative_path, const QByteArray& content) const {
        const QString full_path = QDir(temp_dir_.path()).filePath(relative_path);
        QDir().mkpath(QFileInfo(full_path).absolutePath());
        QFile file(full_path);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            return {};
        }
        if (!content.isEmpty()) {
            if (file.write(content) != content.size()) {
                return {};
            }
        }
        file.close();
        return full_path;
    }

    [[nodiscard]] QString make_subdir(const QString& relative_path) const {
        const QString full_path = QDir(temp_dir_.path()).filePath(relative_path);
        QDir().mkpath(full_path);
        return full_path;
    }

private:
    QTemporaryDir temp_dir_;
    bool had_original_;
    QByteArray original_value_;
};

[[nodiscard]] inline uint32_t crc32_ieee(QByteArrayView data) noexcept {
    uint32_t crc = 0xFFFFFFFFu;
    for (const char ch : data) {
        crc ^= static_cast<uint8_t>(ch);
        for (int bit = 0; bit < 8; ++bit) {
            const uint32_t mask = static_cast<uint32_t>(-(static_cast<int32_t>(crc & 1u)));
            crc = (crc >> 1) ^ (0xEDB88320u & mask);
        }
    }
    return ~crc;
}

inline void append_u16_le(QByteArray& out, uint16_t v) {
    out.append(static_cast<char>(v & 0xFFu));
    out.append(static_cast<char>((v >> 8) & 0xFFu));
}

inline void append_u32_le(QByteArray& out, uint32_t v) {
    out.append(static_cast<char>(v & 0xFFu));
    out.append(static_cast<char>((v >> 8) & 0xFFu));
    out.append(static_cast<char>((v >> 16) & 0xFFu));
    out.append(static_cast<char>((v >> 24) & 0xFFu));
}

inline void append_u32_be(QByteArray& out, uint32_t v) {
    out.append(static_cast<char>((v >> 24) & 0xFFu));
    out.append(static_cast<char>((v >> 16) & 0xFFu));
    out.append(static_cast<char>((v >> 8) & 0xFFu));
    out.append(static_cast<char>(v & 0xFFu));
}

inline void append_png_chunk(QByteArray& out, const char type[4], const QByteArray& payload) {
    append_u32_be(out, static_cast<uint32_t>(payload.size()));
    QByteArray type_and_data;
    type_and_data.reserve(4 + payload.size());
    type_and_data.append(type, 4);
    type_and_data.append(payload);
    out.append(type_and_data);
    append_u32_be(out, crc32_ieee(type_and_data));
}

// PNG minimo valido 1x1 pixel RGBA (com chunks CRC32 corretos e bloco zlib nao comprimido).
[[nodiscard]] inline QByteArray make_minimal_png() {
    QByteArray png("\x89PNG\r\n\x1a\n", 8);

    QByteArray ihdr;
    append_u32_be(ihdr, 1);  // width = 1
    append_u32_be(ihdr, 1);  // height = 1
    ihdr.append(static_cast<char>(8));  // bit depth = 8
    ihdr.append(static_cast<char>(6));  // color type = RGBA
    ihdr.append(static_cast<char>(0));  // compression
    ihdr.append(static_cast<char>(0));  // filter
    ihdr.append(static_cast<char>(0));  // interlace
    append_png_chunk(png, "IHDR", ihdr);

    // Scanline: filter byte (0x00) + RGBA pixel (0xFF, 0x00, 0x80, 0xFF) = 5 bytes
    const QByteArray raw_scanline("\x00\xFF\x00\x80\xFF", 5);
    uint32_t s1 = 1;
    uint32_t s2 = 0;
    for (const char ch : raw_scanline) {
        s1 = (s1 + static_cast<uint8_t>(ch)) % 65521u;
        s2 = (s2 + s1) % 65521u;
    }
    const uint32_t adler = (s2 << 16) | s1;

    QByteArray zlib_stream;
    zlib_stream.append(static_cast<char>(0x78));  // CMF
    zlib_stream.append(static_cast<char>(0x01));  // FLG
    zlib_stream.append(static_cast<char>(0x01));  // BFINAL=1, BTYPE=00 (stored)
    append_u16_le(zlib_stream, 5);                // LEN
    append_u16_le(zlib_stream, static_cast<uint16_t>(~5u));  // NLEN
    zlib_stream.append(raw_scanline);
    append_u32_be(zlib_stream, adler);
    append_png_chunk(png, "IDAT", zlib_stream);

    append_png_chunk(png, "IEND", {});
    return png;
}

// BMP 2x2 pixels 24-bit valido (cabecalho BITMAPFILEHEADER + BITMAPINFOHEADER + 16 bytes de pixels).
[[nodiscard]] inline QByteArray make_minimal_bmp() {
    QByteArray bmp;
    bmp.append("BM", 2);
    append_u32_le(bmp, 54 + 16);  // total size
    append_u32_le(bmp, 0);        // reserved
    append_u32_le(bmp, 54);       // pixel data offset
    append_u32_le(bmp, 40);       // BITMAPINFOHEADER size
    append_u32_le(bmp, 2);        // width = 2
    append_u32_le(bmp, 2);        // height = 2
    append_u16_le(bmp, 1);        // planes
    append_u16_le(bmp, 24);       // bpp
    append_u32_le(bmp, 0);        // BI_RGB
    append_u32_le(bmp, 16);       // image size
    append_u32_le(bmp, 2835);
    append_u32_le(bmp, 2835);
    append_u32_le(bmp, 0);
    append_u32_le(bmp, 0);
    bmp.append(QByteArray(16, '\x7F'));
    return bmp;
}

// WAV PCM mono 8000 Hz, 16-bit, 800 samples (~100 ms).
[[nodiscard]] inline QByteArray make_minimal_wav() {
    const uint32_t data_bytes = 1600;
    QByteArray wav;
    wav.append("RIFF", 4);
    append_u32_le(wav, 36 + data_bytes);
    wav.append("WAVE", 4);
    wav.append("fmt ", 4);
    append_u32_le(wav, 16);     // PCM chunk size
    append_u16_le(wav, 1);      // PCM format
    append_u16_le(wav, 1);      // mono
    append_u32_le(wav, 8000);   // sample rate
    append_u32_le(wav, 16000);  // byte rate
    append_u16_le(wav, 2);      // block align
    append_u16_le(wav, 16);     // bits per sample
    wav.append("data", 4);
    append_u32_le(wav, data_bytes);
    wav.append(QByteArray(static_cast<qsizetype>(data_bytes), '\x00'));
    return wav;
}

// Arquivo ZIP STORE valido com entrada unica, diretorio central e EOCD.
[[nodiscard]] inline QByteArray make_minimal_zip(const QByteArray& entry_name, const QByteArray& payload) {
    const uint32_t crc = crc32_ieee(payload);
    const uint32_t sz = static_cast<uint32_t>(payload.size());
    const uint16_t name_len = static_cast<uint16_t>(entry_name.size());

    QByteArray zip;
    // Local file header
    append_u32_le(zip, 0x04034B50u);
    append_u16_le(zip, 20);
    append_u16_le(zip, 0);
    append_u16_le(zip, 0);  // method = STORE
    append_u16_le(zip, 0);
    append_u16_le(zip, 0);
    append_u32_le(zip, crc);
    append_u32_le(zip, sz);
    append_u32_le(zip, sz);
    append_u16_le(zip, name_len);
    append_u16_le(zip, 0);
    zip.append(entry_name);
    zip.append(payload);

    const uint32_t cd_offset = static_cast<uint32_t>(zip.size());
    // Central directory header
    append_u32_le(zip, 0x02014B50u);
    append_u16_le(zip, 20);
    append_u16_le(zip, 20);
    append_u16_le(zip, 0);
    append_u16_le(zip, 0);
    append_u16_le(zip, 0);
    append_u16_le(zip, 0);
    append_u32_le(zip, crc);
    append_u32_le(zip, sz);
    append_u32_le(zip, sz);
    append_u16_le(zip, name_len);
    append_u16_le(zip, 0);
    append_u16_le(zip, 0);
    append_u16_le(zip, 0);
    append_u16_le(zip, 0);
    append_u32_le(zip, 0);
    append_u32_le(zip, 0);  // local header offset = 0
    zip.append(entry_name);

    const uint32_t cd_size = static_cast<uint32_t>(zip.size()) - cd_offset;
    // End of central directory record
    append_u32_le(zip, 0x06054B50u);
    append_u16_le(zip, 0);
    append_u16_le(zip, 0);
    append_u16_le(zip, 1);
    append_u16_le(zip, 1);
    append_u32_le(zip, cd_size);
    append_u32_le(zip, cd_offset);
    append_u16_le(zip, 0);
    return zip;
}

// Executavel PE32+ (x64) sintetico bem-formado para testes de parser sem executar codigo.
[[nodiscard]] inline QByteArray make_minimal_pe64() {
    QByteArray pe(512, '\x00');
    pe[0] = 'M';
    pe[1] = 'Z';
    // e_lfanew @ 0x3C = 0x80
    pe[0x3C] = static_cast<char>(0x80);

    // PE signature @ 0x80
    pe[0x80] = 'P';
    pe[0x81] = 'E';
    pe[0x82] = '\0';
    pe[0x83] = '\0';

    // COFF FileHeader @ 0x84 (20 bytes)
    // Machine = 0x8664 (x64)
    pe[0x84] = static_cast<char>(0x64);
    pe[0x85] = static_cast<char>(0x86);
    // NumberOfSections = 1
    pe[0x86] = 1;
    // TimeDateStamp @ 0x88 = 0x67000000
    pe[0x8B] = 0x67;
    // SizeOfOptionalHeader @ 0x94 = 0xF0 (240 bytes)
    pe[0x94] = static_cast<char>(0xF0);
    // Characteristics @ 0x96 = 0x0022 (EXECUTABLE_IMAGE | LARGE_ADDRESS_AWARE)
    pe[0x96] = 0x22;

    // OptionalHeader PE32+ @ 0x98: Magic = 0x020B
    pe[0x98] = 0x0B;
    pe[0x99] = 0x02;
    // MajorLinkerVersion = 14
    pe[0x9A] = 14;
    // Subsystem @ 0xDC (= 0x98 + 0x44) = 3 (WINDOWS_CUI)
    pe[0xDC] = 3;

    return pe;
}

[[nodiscard]] inline QByteArray make_uniform_256_bytes(qsizetype repeat_count) {
    QByteArray out;
    out.reserve(repeat_count * 256);
    for (qsizetype r = 0; r < repeat_count; ++r) {
        for (int b = 0; b < 256; ++b) {
            out.append(static_cast<char>(b));
        }
    }
    return out;
}

[[nodiscard]] inline QByteArray make_deterministic_high_entropy_bytes(
    qsizetype byte_count,
    uint64_t seed = 0x9E3779B97F4A7C15ULL) {
    QByteArray out;
    out.reserve(byte_count);
    uint64_t x = seed;
    while (out.size() < byte_count) {
        x += 0x9E3779B97F4A7C15ULL;
        uint64_t z = x;
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
        z = z ^ (z >> 31);
        for (int i = 0; i < 8 && out.size() < byte_count; ++i) {
            out.append(static_cast<char>((z >> (i * 8)) & 0xFFu));
        }
    }
    return out;
}

}  // namespace linceu::test
