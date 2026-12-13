// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QFile>
#include <QMutex>
#include <QString>

#include <format>
#include <string>
#include <utility>

namespace source::utils {

class Logger {
public:
    void debug(const QString& message) const;
    void info(const QString& message) const;
    void warning(const QString& message) const;
    void error(const QString& message, bool exc_info = false) const;
    void critical(const QString& message, bool exc_info = true) const;

    template <typename... Args>
    void debug_fmt(std::format_string<Args...> fmt, Args&&... args) const {
        debug(QString::fromStdString(std::format(fmt, std::forward<Args>(args)...)));
    }

    template <typename... Args>
    void info_fmt(std::format_string<Args...> fmt, Args&&... args) const {
        info(QString::fromStdString(std::format(fmt, std::forward<Args>(args)...)));
    }

    template <typename... Args>
    void warning_fmt(std::format_string<Args...> fmt, Args&&... args) const {
        warning(QString::fromStdString(std::format(fmt, std::forward<Args>(args)...)));
    }

    template <typename... Args>
    void error_fmt(std::format_string<Args...> fmt, Args&&... args) const {
        error(QString::fromStdString(std::format(fmt, std::forward<Args>(args)...)));
    }

    template <typename... Args>
    void critical_fmt(std::format_string<Args...> fmt, Args&&... args) const {
        critical(QString::fromStdString(std::format(fmt, std::forward<Args>(args)...)));
    }

private:
    void write(const QString& level, const QString& message) const;
};

class LogManager {
public:
    static Logger& get_logger();
    static QString get_log_file();
    static QString ensure_unicode(const QString& message);

    static void debug(const QString& message);
    static void info(const QString& message);
    static void warning(const QString& message);
    static void error(const QString& message, bool exc_info = false);
    static void critical(const QString& message, bool exc_info = true);

    template <typename... Args>
    static void debug_fmt(std::format_string<Args...> fmt, Args&&... args) {
        get_logger().debug_fmt(fmt, std::forward<Args>(args)...);
    }

    template <typename... Args>
    static void info_fmt(std::format_string<Args...> fmt, Args&&... args) {
        get_logger().info_fmt(fmt, std::forward<Args>(args)...);
    }

    template <typename... Args>
    static void warning_fmt(std::format_string<Args...> fmt, Args&&... args) {
        get_logger().warning_fmt(fmt, std::forward<Args>(args)...);
    }

    template <typename... Args>
    static void error_fmt(std::format_string<Args...> fmt, Args&&... args) {
        get_logger().error_fmt(fmt, std::forward<Args>(args)...);
    }

    template <typename... Args>
    static void critical_fmt(std::format_string<Args...> fmt, Args&&... args) {
        get_logger().critical_fmt(fmt, std::forward<Args>(args)...);
    }

    static void configure_logging();
};

}  // namespace source::utils
