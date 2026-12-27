#include "logger.hpp"

#include "logger_error.hpp"

#include <cerrno>

namespace pgax::utils::logger {

LogConfig Init(const std::string& config) {
	if (config.empty()) {
		throw exceptions::LoggerError("wal path is empty", EINVAL);
	}
	// TODO: open and mmap the file
	return LogConfig{.mmap_file = config};
}

Logger::Logger(std::string name, std::filesystem::path file_path, const LogConfig& config)
    : name(std::move(name)), file_path(std::move(file_path)) {
	// TODO: register file_path in the mmap header
}

void Logger::Trace(std::string_view message) noexcept {
	AppendLog(Level::TRACE, message);
}

void Logger::Debug(std::string_view message) noexcept {
	AppendLog(Level::DEBUG, message);
}

void Logger::Info(std::string_view message) noexcept {
	AppendLog(Level::INFO, message);
}

void Logger::Warn(std::string_view message) noexcept {
	AppendLog(Level::WARN, message);
}

void Logger::Error(std::string_view message) noexcept {
	AppendLog(Level::ERROR, message);
}

void Logger::Fatal(std::string_view message) noexcept {
	AppendLog(Level::FATAL, message);
}

void Logger::AppendLog(Level level, std::string_view message) noexcept {
}

LogWriter::LogWriter(Level min_filter_level, const LogConfig& config) {
}

LogWriter::~LogWriter() {
}

} // namespace pgax::utils::logger
