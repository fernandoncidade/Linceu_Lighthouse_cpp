// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "gmet_19_GetTipoArquivo.h"

#include <QFileInfo>
#include <QStringView>

#include <array>
#include <string_view>

#include "source/ui/ui_12_LocalizadorQt.h"
#include "source/utils/Cpp23ModernCore.h"
#include "source/utils/LogManager.h"

namespace source::services::GerenciamentoMetadados {

namespace {

using linceu::cxx23::binary_search_ext;
using linceu::cxx23::copy_qstring_lower_ascii_tail;
using linceu::cxx23::extract_lower_ext_ascii;
using linceu::cxx23::filename_view;
using linceu::cxx23::is_strictly_sorted_lowercase;
using linceu::cxx23::qstring_contains_ascii_ci;

constexpr auto kTempExts = std::to_array<std::string_view>({
    "$$", "cache", "crdownload", "download", "lock", "old", "part",
    "partial", "swo", "swp", "temp", "thumb", "tmp", "~"
});
static_assert(is_strictly_sorted_lowercase(kTempExts));

constexpr auto kImageExts = std::to_array<std::string_view>({
    "3fr", "ai", "apng", "ari", "art", "arw", "avif", "bay", "bmp", "bpg",
    "cap", "cd5", "cif", "cin", "cmyk", "cpt", "cr2", "cr3", "dcr", "dcx",
    "dds", "dib", "djvu", "dng", "dpx", "drw", "ecw", "emf", "eps", "erf",
    "exr", "fff", "fig", "fits", "flc", "fli", "flic", "fpx", "gbr", "gif",
    "gpr", "hdr", "heic", "heif", "hif", "icns", "ico", "iff", "iiq", "indd",
    "j2c", "j2k", "jbig", "jfif", "jif", "jp2", "jpc", "jpe", "jpeg", "jpg",
    "jps", "jxr", "k25", "kdc", "lbm", "mac", "mdc", "mef", "mng", "mos",
    "mpo", "mrw", "msp", "nef", "nitf", "nrw", "orf", "otb", "pam", "pat",
    "pbm", "pcd", "pct", "pcx", "pef", "pgm", "pic", "pict", "pjpeg", "png",
    "pnm", "ppm", "psb", "psd", "ptx", "pxn", "qoi", "qti", "qtif", "r3d",
    "raf", "ras", "raw", "rgb", "rgba", "rle", "rw2", "rwl", "rwz", "sgi",
    "sid", "sr2", "srf", "srw", "sun", "svg", "targa", "tga", "tif", "tiff",
    "viff", "vtf", "wbmp", "webp", "wmf", "x3f", "xbm", "xpm", "xwd"
});
static_assert(is_strictly_sorted_lowercase(kImageExts));

constexpr auto kAudioExts = std::to_array<std::string_view>({
    "3ga", "aac", "ac3", "aif", "aifc", "aiff", "alac", "amr", "ape", "au",
    "awb", "bwf", "caf", "dsf", "dts", "dtshd", "eac3", "flac", "kar", "m4a",
    "m4b", "m4r", "mid", "midi", "mka", "mp+", "mp3", "mpc", "mpp", "oga",
    "ogg", "opus", "ra", "ram", "rf64", "snd", "spx", "tta", "wav", "wave",
    "weba", "wma", "wv"
});
static_assert(is_strictly_sorted_lowercase(kAudioExts));

constexpr auto kVideoExts = std::to_array<std::string_view>({
    "3g2", "3gp", "asf", "avi", "dat", "divx", "f4v", "flv", "m1v", "m2ts",
    "m2v", "m4v", "mkv", "mov", "mp4", "mpe", "mpeg", "mpg", "mpv", "mts",
    "ogv", "qt", "rm", "rmvb", "tp", "trp", "ts", "vob", "webm", "wmv"
});
static_assert(is_strictly_sorted_lowercase(kVideoExts));

constexpr auto kSpreadsheetExts = std::to_array<std::string_view>({
    "123", "ab2", "ab3", "aws", "bcsv", "clf", "csv", "dif", "et", "fm",
    "gnumeric", "gsheet", "mar", "nmbtemplate", "numbers", "ods", "prn", "qpw",
    "sdc", "slk", "stc", "sxc", "tsv", "vc", "wb1", "wb2", "wb3", "wk1", "wk3",
    "wk4", "wks", "xlr", "xls", "xlsb", "xlsm", "xlsx", "xlt", "xltm", "xltx",
    "xlw", "xml"
});
static_assert(is_strictly_sorted_lowercase(kSpreadsheetExts));

constexpr auto kPresentationExts = std::to_array<std::string_view>({
    "fods", "gslides", "key", "keynote", "nb", "odg", "odp", "otp", "pez",
    "pot", "potm", "potx", "pps", "ppsm", "ppsx", "ppt", "pptm", "pptx", "sdd",
    "sdp", "shf", "show", "sti", "sxd", "sxi", "watch"
});
static_assert(is_strictly_sorted_lowercase(kPresentationExts));

constexpr auto kDocumentExts = std::to_array<std::string_view>({
    "1st", "abw", "ans", "asc", "ascii", "azw", "azw3", "bib", "ceb", "chm",
    "cwk", "diz", "djvu", "doc", "docm", "docx", "dotm", "dotx", "dox", "dvi",
    "eml", "epub", "err", "etf", "exc", "faq", "fb2", "gdoc", "gdraw", "gform",
    "gmap", "gslides", "gtable", "ibooks", "idx", "info", "kwd", "latex", "lit",
    "log", "lrc", "lwp", "man", "map", "mbp", "mcw", "md5", "me", "mobi", "msg",
    "nb", "nfo", "odm", "odt", "ost", "oxps", "pages", "pdb", "pdf", "pml",
    "prc", "ps", "pst", "psw", "pub", "readme", "rel", "rtf", "rtfd", "sdw",
    "sig", "srt", "stw", "sub", "sxw", "tcr", "tex", "tsv", "txt", "uue",
    "vcard", "vcf", "wn", "wp", "wp5", "wp6", "wpd", "wps", "wri", "xps", "zrtf"
});
static_assert(is_strictly_sorted_lowercase(kDocumentExts));

constexpr auto kSourceExts = std::to_array<std::string_view>({
    "abap", "ada", "ahk", "asm", "asp", "aspx", "au3", "bas", "bat", "c", "cc",
    "cgi", "cl", "clj", "cljs", "cob", "coffee", "cpp", "cr", "cs", "css", "cu",
    "cxx", "d", "dart", "db2", "e", "ecl", "el", "elm", "erl", "ex", "exs",
    "f90", "fcgi", "for", "fs", "fsi", "fsx", "gml", "go", "groovy", "h", "hpp",
    "hs", "htm", "html", "hx", "hxx", "inc", "ino", "ipynb", "java", "jl", "js",
    "json", "jsp", "jsx", "kt", "kts", "l", "lgt", "lisp", "lsp", "lua", "m",
    "md", "mht", "mhtml", "mjs", "ml", "mli", "mm", "n", "nim", "p", "pas",
    "php", "phtml", "pl", "plx", "pm", "pmc", "pod", "pp", "prg", "pro", "ps1",
    "ps1xml", "psc1", "psd1", "psgi", "psm1", "psql", "pssc", "purs", "py", "r",
    "rb", "red", "rkt", "rs", "rst", "s", "sb2", "sb3", "sbt", "sc", "scala",
    "scm", "scpt", "sh", "sql", "ss", "svg", "swift", "syms", "tcl", "ts",
    "tsx", "v", "vala", "vb", "vbs", "vbscript", "vhdl", "xhtml", "xml", "y",
    "yaml", "yml"
});
static_assert(is_strictly_sorted_lowercase(kSourceExts));

constexpr auto kDatabaseExts = std::to_array<std::string_view>({
    "4db", "4dd", "abs", "abx", "accdb", "adb", "adf", "adp", "alf", "ask",
    "btr", "cat", "cdb", "daconnections", "daschema", "dat", "db", "db-journal",
    "db2", "db3", "dbc", "dbf", "dmp", "dta", "frm", "gdb", "ibd", "idb",
    "kexi", "kexic", "kexis", "ldf", "lirs", "mdb", "mdf", "myd", "myi", "ndb",
    "ndf", "nwdb", "ora", "pan", "par", "pdb", "pdi", "pdm", "pnz", "rpd", "rsd",
    "sav", "sbf", "sdb", "sds", "sl3", "spss", "sql", "sqlite", "sqlite2",
    "sqlite3", "sqlitedb", "udl", "wdb"
});
static_assert(is_strictly_sorted_lowercase(kDatabaseExts));

constexpr auto kExecutableExts = std::to_array<std::string_view>({
    "a", "action", "apk", "app", "appimage", "bat", "bin", "binarypb", "blob",
    "bpl", "bsp", "cab", "cgi", "cmd", "com", "cpl", "crx", "deb", "dek", "dll",
    "drv", "dylib", "ear", "elf", "ex4", "ex_", "exe", "fpi", "fst", "fxp",
    "gadget", "gs", "ham", "hyb", "ipa", "ipf", "isu", "jar", "jse", "ldb",
    "leveldb", "lnk", "mel", "mod", "mrc", "ms", "msi", "msix", "msu", "mxe",
    "o", "obs", "ocx", "otf", "out", "paf.exe", "pbtxt", "phar", "pif", "pkg",
    "pma", "prg", "pyc", "pyo", "rgs", "rpm", "run", "scar", "scb", "scpt",
    "scr", "sfx", "shb", "so", "sys", "tflite", "u3p", "udf", "upx", "vbs",
    "vpm", "widget", "workflow", "ws", "wsf", "xap", "xpi", "zl9"
});
static_assert(is_strictly_sorted_lowercase(kExecutableExts));

constexpr auto kCompressedExts = std::to_array<std::string_view>({
    "001", "002", "7z", "a00", "a01", "a02", "ace", "ain", "alz", "apa", "apk",
    "arc", "arj", "ark", "b1", "ba", "bh", "bin", "bz2", "cab", "car", "cbr",
    "cbz", "cfs", "cso", "cue", "dar", "dd", "deb", "dmg", "ear", "egg", "ess",
    "f", "gbs", "gz", "gza", "ha", "hqx", "ice", "img", "ipg", "iso", "jar",
    "kgb", "lbr", "lha", "lqr", "lz", "lzh", "lzo", "lzx", "mbw", "mpq", "nth",
    "p7m", "pak", "part", "partimg", "pb", "pb.gz", "pea", "pkg", "puz", "r00",
    "r01", "r02", "rar", "rk", "rpm", "s7z", "sda", "sea", "sen", "sfx", "shar",
    "shk", "shr", "sit", "sitx", "tar", "tar.bz2", "tar.gz", "tar.xz", "tar.z",
    "taz", "tbz", "tbz2", "tgz", "tlz", "uc", "uc2", "uha", "vsi", "wad", "war",
    "wim", "xar", "xef", "xz", "z", "zip", "zipx", "zlib", "zoo"
});
static_assert(is_strictly_sorted_lowercase(kCompressedExts));

constexpr auto kBackupExts = std::to_array<std::string_view>({
    "$$$", "$bk", "@@@", "abk", "arc", "auto", "b@k", "bac", "backup", "bak",
    "bkf", "bkp", "bup", "fbk", "gho", "ibackup", "mbk", "old", "orig", "rbk",
    "sav", "save", "sbk", "sik", "sn1", "sn2", "sn3", "sna", "swm", "tib",
    "tmp", "wbk", "~bk"
});
static_assert(is_strictly_sorted_lowercase(kBackupExts));

constexpr auto kLogExts = std::to_array<std::string_view>({
    "audit", "blg", "clg", "core", "dat", "dmp", "dump", "err", "etl", "evt",
    "evtx", "glog", "history", "hprof", "journal", "lg", "log", "lst", "out",
    "prn", "svclog", "trace", "trc", "txt", "wrn"
});
static_assert(is_strictly_sorted_lowercase(kLogExts));

constexpr auto kConfigExts = std::to_array<std::string_view>({
    "bashrc", "cf", "cfg", "cnf", "conf", "config", "cshrc", "desktop",
    "ds_store", "editorconfig", "env", "gitconfig", "htaccess", "htpasswd",
    "inf", "ini", "json", "login", "logout", "manifest", "npmrc", "opt",
    "options", "plist", "prefs", "pro", "profile", "props", "rc", "reg", "scr",
    "settings", "sln", "sys", "toml", "user", "vcxproj", "xcu", "xmc", "xml",
    "yaml", "yml", "zshrc"
});
static_assert(is_strictly_sorted_lowercase(kConfigExts));

constexpr auto kFontExts = std::to_array<std::string_view>({
    "afm", "bdf", "dfont", "eot", "fnt", "fon", "otf", "pcf", "pfb", "pfm",
    "snf", "ttf", "woff", "woff2"
});
static_assert(is_strictly_sorted_lowercase(kFontExts));

constexpr auto kSystemExts = std::to_array<std::string_view>({
    "acm", "ani", "ax", "bpl", "cer", "com", "cpl", "crt", "cur", "dcm", "der",
    "drv", "ds", "dwg", "efi", "grd", "icl", "icls", "ime", "job", "kbd", "mui",
    "nls", "p7b", "plt", "rom", "rsrc", "sdi", "sfc", "spl", "sve", "theme",
    "vxd", "win"
});
static_assert(is_strictly_sorted_lowercase(kSystemExts));

constexpr auto kGisExts = std::to_array<std::string_view>({
    "aprx", "dbf", "gdb", "geojson", "geotiff", "gpx", "kml", "kmz", "las",
    "laz", "lyr", "lyrx", "mbtiles", "mxd", "prj", "qgs", "qgz", "sbn", "sbx",
    "shp", "shx", "topojson"
});
static_assert(is_strictly_sorted_lowercase(kGisExts));

constexpr auto kVirtualDiskExts = std::to_array<std::string_view>({
    "hdd", "hds", "pvm", "qcow", "qcow2", "qed", "vbox", "vbox-prev", "vdi",
    "vhd", "vhdx", "vmdk"
});
static_assert(is_strictly_sorted_lowercase(kVirtualDiskExts));

inline bool matches_compound_compressed(std::string_view tail_lower) noexcept {
    return tail_lower.ends_with(".tar.gz")
           || tail_lower.ends_with(".tar.bz2")
           || tail_lower.ends_with(".tar.xz")
           || tail_lower.ends_with(".tar.z")
           || tail_lower.ends_with(".pb.gz");
}

}  // namespace

QString extensao_tipo_preferencial(const QString& nome_arquivo) {
    std::array<char, 64> ext_buf{};
    const std::string_view ext = extract_lower_ext_ascii(nome_arquivo, ext_buf);
    if (ext == "lnk") {
        return QStringLiteral("lnk");
    }
    if (ext == "db-shm") {
        return QStringLiteral("db-shm");
    }
    if (ext == "db-wal") {
        return QStringLiteral("db-wal");
    }
    return {};
}

QString identificar_tipo_arquivo(const QString& caminho, source::ui::LocalizadorQt* loc, const QString& nome_arquivo) {
    try {
        const QStringView nome = nome_arquivo.isEmpty() ? filename_view(caminho) : filename_view(nome_arquivo);
        std::array<char, 64> ext_buf{};
        const std::string_view ext = extract_lower_ext_ascii(nome, ext_buf);

        // Keep "tipo" consistent: .tmp/.TMP files should report their extension.
        if (ext == "tmp") {
            return QStringLiteral("tmp");
        }
        if (ext == "lnk") {
            return QStringLiteral("lnk");
        }
        if (ext == "db-shm") {
            return QStringLiteral("db-shm");
        }
        if (ext == "db-wal") {
            return QStringLiteral("db-wal");
        }

        const auto t = [&](const QString& key, const QString& fallback) {
            return loc ? loc->get_text(key) : fallback;
        };

        if (binary_search_ext(kTempExts, ext)
            || nome.startsWith(u"~$")
            || nome.startsWith(u"._")
            || nome.startsWith(u".#")) {
            return t(QStringLiteral("file_temp"), QStringLiteral("file_temp"));
        }

        if (binary_search_ext(kImageExts, ext)) {
            return t(QStringLiteral("file_image"), QStringLiteral("file_image"));
        }
        if (binary_search_ext(kAudioExts, ext)) {
            return t(QStringLiteral("file_audio"), QStringLiteral("file_audio"));
        }
        if (binary_search_ext(kVideoExts, ext)) {
            return t(QStringLiteral("file_video"), QStringLiteral("file_video"));
        }
        if (binary_search_ext(kSpreadsheetExts, ext)) {
            return t(QStringLiteral("file_spreadsheet"), QStringLiteral("file_spreadsheet"));
        }
        if (binary_search_ext(kPresentationExts, ext)) {
            return t(QStringLiteral("file_presentation"), QStringLiteral("file_presentation"));
        }
        if (binary_search_ext(kDatabaseExts, ext) || binary_search_ext(kGisExts, ext)) {
            return t(QStringLiteral("file_database"), QStringLiteral("file_database"));
        }

        std::array<char, 128> tail_buf{};
        const std::string_view tail_lower = copy_qstring_lower_ascii_tail(nome, tail_buf);

        if (binary_search_ext(kExecutableExts, ext)
            || binary_search_ext(kFontExts, ext)
            || binary_search_ext(kSystemExts, ext)
            || tail_lower.ends_with(".paf.exe")) {
            return t(QStringLiteral("file_executable"), QStringLiteral("file_executable"));
        }
        if (binary_search_ext(kCompressedExts, ext)
            || binary_search_ext(kVirtualDiskExts, ext)
            || matches_compound_compressed(tail_lower)) {
            return t(QStringLiteral("file_compressed"), QStringLiteral("file_compressed"));
        }
        if (binary_search_ext(kBackupExts, ext)) {
            return t(QStringLiteral("file_backup"), QStringLiteral("file_backup"));
        }
        if (ext == "log" || qstring_contains_ascii_ci(nome, "log")) {
            return t(QStringLiteral("file_log"), QStringLiteral("file_log"));
        }
        if (binary_search_ext(kDocumentExts, ext)) {
            return t(QStringLiteral("file_document"), QStringLiteral("file_document"));
        }
        if (binary_search_ext(kConfigExts, ext)) {
            return t(QStringLiteral("file_config"), QStringLiteral("file_config"));
        }
        if (binary_search_ext(kLogExts, ext)) {
            return t(QStringLiteral("file_log"), QStringLiteral("file_log"));
        }
        if (binary_search_ext(kSourceExts, ext)) {
            return t(QStringLiteral("file_source_code"), QStringLiteral("file_source_code"));
        }

        if (QFileInfo(caminho).isDir()) {
            return t(QStringLiteral("folder"), QStringLiteral("folder"));
        }
        return t(QStringLiteral("file_unknown"), QStringLiteral("file_unknown"));
    } catch (...) {
        source::utils::LogManager::get_logger().error(QStringLiteral("Erro ao identificar tipo de arquivo"), true);
        return QStringLiteral("file_unknown");
    }
}

}  // namespace source::services::GerenciamentoMetadados
