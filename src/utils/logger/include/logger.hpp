#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem> // IWYU pragma: export
#include <format>
#include <string>      // IWYU pragma: export
#include <string_view> // IWYU pragma: export
#include <utility>     // IWYU pragma: export

namespace pgax::utils::logger {

struct LogConfig {
	std::filesystem::path mmap_file;
};

LogConfig Init(const std::string& config); // going to be replaced with config struct once config lib is made

enum class Level : std::uint8_t { TRACE, DEBUG, INFO, WARN, ERROR, FATAL, OFF };

constexpr std::size_t MaxMessage = 240;

class Logger {
public:
	Logger(std::string name, std::filesystem::path file_path, const LogConfig& config);

	void Trace(std::string_view message) noexcept;
	void Debug(std::string_view message) noexcept;
	void Info(std::string_view message) noexcept;
	void Warn(std::string_view message) noexcept;
	void Error(std::string_view message) noexcept;
	void Fatal(std::string_view message) noexcept;

	template <typename... ARGS>
	void TraceF(std::format_string<ARGS...> fmt, ARGS&&... args) noexcept {
		AppendLogF(Level::TRACE, fmt, std::forward<ARGS>(args)...);
	}
	template <typename... ARGS>
	void DebugF(std::format_string<ARGS...> fmt, ARGS&&... args) noexcept {
		AppendLogF(Level::DEBUG, fmt, std::forward<ARGS>(args)...);
	}
	template <typename... ARGS>
	void InfoF(std::format_string<ARGS...> fmt, ARGS&&... args) noexcept {
		AppendLogF(Level::INFO, fmt, std::forward<ARGS>(args)...);
	}
	template <typename... ARGS>
	void WarnF(std::format_string<ARGS...> fmt, ARGS&&... args) noexcept {
		AppendLogF(Level::WARN, fmt, std::forward<ARGS>(args)...);
	}
	template <typename... ARGS>
	void ErrorF(std::format_string<ARGS...> fmt, ARGS&&... args) noexcept {
		AppendLogF(Level::ERROR, fmt, std::forward<ARGS>(args)...);
	}
	template <typename... ARGS>
	void FatalF(std::format_string<ARGS...> fmt, ARGS&&... args) noexcept {
		AppendLogF(Level::FATAL, fmt, std::forward<ARGS>(args)...);
	}

private:
	void AppendLog(Level level, std::string_view message) noexcept;

	template <typename... ARGS>
	void AppendLogF(Level level, std::format_string<ARGS...> fmt, ARGS&&... args) noexcept {
		// TODO: format, then call AppendLog
	}

	std::string name;
	std::filesystem::path file_path;
};

class LogWriter {
public:
	LogWriter(Level min_filter_level,
	          const LogConfig& config); // read from mmap and flush everything from checkpoint to the latest point
	~LogWriter();                       // trigger flush entire thing
};

} // namespace pgax::utils::logger
