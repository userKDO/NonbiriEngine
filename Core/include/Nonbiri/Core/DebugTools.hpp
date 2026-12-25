#pragma once

#include <string>
#include <format>
#include <utility>

namespace Debug {
	enum class ErrorType {
		WARNING = 0,
		ERROR,
		INFO
	};

	class Logger {
		public:
			static void LogWarning(const std::string& log_msg);
			static void LogError(const std::string& log_msg);
			static void LogInfo(const std::string& log_msg);
			
			template<typename... Args>
			static void LogWarning(std::format_string<Args...> fmt, Args&&... args) {
				LogWarning(std::format(fmt, std::forward<Args>(args)...));
			}
			
			template<typename... Args>
			static void LogError(std::format_string<Args...> fmt, Args&&... args) {
				LogError(std::format(fmt, std::forward<Args>(args)...));
			}
			
			template<typename... Args>
			static void LogInfo(std::format_string<Args...> fmt, Args&&... args) {
				LogInfo(std::format(fmt, std::forward<Args>(args)...));
			}
			
		private:
			static void LogWarningInternal(const std::string& log_msg);
			static void LogErrorInternal(const std::string& log_msg);
			static void LogInfoInternal(const std::string& log_msg);
			
	};

}
