#pragma once

#include <string>
#include <system_error>

namespace pgax::exceptions {

class LoggerError : public std::system_error {
public:
	LoggerError(const std::string& message, int error) : std::system_error(error, std::generic_category(), message) {
	}
};

} // namespace pgax::exceptions
