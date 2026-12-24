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
			void LogWarning(const std::string& log_msg);
			void LogError(const std::string& log_msg);
			void LogInfo(const std::string& log_msg);
		private:
			void LogWarningInternal(const std::string& log_msg);
			void LogErrorInternal(const std::string& log_msg);
			void LogInfoInternal(const std::string& log_msg);
			
	};

}
