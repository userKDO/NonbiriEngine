#pragma once

#include <string>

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
		private:
			static void LogWarningInternal(const std::string& log_msg);
			static void LogErrorInternal(const std::string& log_msg);
			static void LogInfoInternal(const std::string& log_msg);
			
	};

}
