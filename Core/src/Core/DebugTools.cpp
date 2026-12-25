#include "Nonbiri/Core/DebugTools.hpp"

#include <iostream>
#include <fstream>
#include <chrono>
#include <format>
#include <string>

namespace Debug {
	

	void Logger::LogWarningInternal(const std::string& log_msg) {
		std::ofstream file("logs.log", std::ios::app);
		
		if (!file.is_open()) {
			std::cerr << "An error occured: could not open file\n";
			return;
		}
		
		auto now = std::chrono::system_clock::now();
		std::string formatted_log = std::format("[WARNING] ({:%Y-%m-%d %H:%M:%S}): {}\n",
														std::chrono::floor<std::chrono::seconds>(now),
														log_msg);
		
		file << formatted_log;
		std::cout << formatted_log;
	}
	
	void Logger::LogErrorInternal(const std::string& log_msg) {
		std::ofstream file("logs.log", std::ios::app);
		
		if (!file.is_open()) {
			std::cerr << "An error occured: could not open file\n";
			return;
		}
		
		auto now = std::chrono::system_clock::now();
		std::string formatted_log = std::format("[ERROR] ({:%Y-%m-%d %H:%M:%S}): {}\n",
														std::chrono::floor<std::chrono::seconds>(now),
														log_msg);
		
		file << formatted_log;
		std::cout << formatted_log;
	}
	
	void Logger::LogInfoInternal(const std::string& log_msg) {
		std::ofstream file("logs.log", std::ios::app);
	
		if (!file.is_open()) {
			std::cerr << "An error occured: could not open file\n";
			return;
		}
		
		auto now = std::chrono::system_clock::now();
		std::string formatted_log = std::format("[INFO] ({:%Y-%m-%d %H:%M:%S}): {}\n",
														std::chrono::floor<std::chrono::seconds>(now),
														log_msg);
														
		file << formatted_log;
		std::cout << formatted_log;
	}
	
	//PUBLIC ONES
	
	void Logger::LogWarning(const std::string& log_msg) {
		Logger::LogWarningInternal(log_msg);
	}
	
	void Logger::LogError(const std::string& log_msg) {
		Logger::LogErrorInternal(log_msg);
	}
	
	void Logger::LogInfo(const std::string& log_msg) {
		Logger::LogInfoInternal(log_msg);
	}
}
