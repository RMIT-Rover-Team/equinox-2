/*
 * logger.h
 * File logging for the onboard programs.
 */
#pragma once

#include <memory>
#include <string>

#include <spdlog/spdlog.h>

// Creates a thread-safe logger that writes only to
// ~/logs/eq2/<YYYY-MM-DD-HH-MM-SS>-<name>.log.
// It doesn't print to the terminal or replace spdlog's default logger.
// Never returns null: if the file can't be opened, the logger discards
// everything so callers can log without checking.
std::shared_ptr<spdlog::logger> make_file_logger(const std::string &name);

// A shared logger that discards everything. Default for classes that take an
// optional logger, so they can always log without checking for null.
std::shared_ptr<spdlog::logger> null_logger();
