#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <mutex>
#include <memory>
#include <sstream>
#include <chrono>
#include <iomanip>
#include <iostream>

// Log levels
enum class LogLevel {
    TRACE = 0,
    DEBUG = 1,
    INFO = 2,
    WARN = 3,
    ERROR = 4,
    FATAL = 5
};

// Error codes for VPN operations
enum class VPNError {
    SUCCESS = 0,
    SOCKET_ERROR = 1000,
    BIND_ERROR = 1001,
    LISTEN_ERROR = 1002,
    ACCEPT_ERROR = 1003,
    CONNECT_ERROR = 1004,
    SEND_ERROR = 1005,
    RECV_ERROR = 1006,
    TIMEOUT_ERROR = 1007,
    
    CONFIG_ERROR = 2000,
    CONFIG_FILE_NOT_FOUND = 2001,
    CONFIG_PARSE_ERROR = 2002,
    CONFIG_VALIDATION_ERROR = 2003,
    
    ENCRYPTION_ERROR = 3000,
    ENCRYPTION_INIT_ERROR = 3001,
    ENCRYPTION_KEY_ERROR = 3002,
    DECRYPTION_ERROR = 3003,
    
    PACKET_ERROR = 4000,
    PACKET_INVALID = 4001,
    PACKET_TOO_LARGE = 4002,
    PACKET_CHECKSUM_ERROR = 4003,
    
    AUTHENTICATION_ERROR = 5000,
    AUTH_FAILED = 5001,
    AUTH_TIMEOUT = 5002,
    
    MEMORY_ERROR = 6000,
    ALLOCATION_FAILED = 6001,
    
    UNKNOWN_ERROR = 9999
};

// Exception class for VPN errors
class VPNException : public std::exception {
public:
    VPNException(VPNError code, const std::string& message)
        : error_code_(code), message_(message) {
        full_message_ = "[" + std::to_string(static_cast<int>(code)) + "] " + message;
    }
    
    const char* what() const noexcept override {
        return full_message_.c_str();
    }
    
    VPNError getErrorCode() const { return error_code_; }
    const std::string& getMessage() const { return message_; }
    
private:
    VPNError error_code_;
    std::string message_;
    std::string full_message_;
};

// Logger class for thread-safe logging
class Logger {
public:
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }
    
    // Initialize logger with file output
    bool initialize(const std::string& log_file, LogLevel min_level = LogLevel::INFO);
    
    // Set minimum log level
    void setLogLevel(LogLevel level) { min_level_ = level; }
    
    // Enable/disable console output
    void setConsoleOutput(bool enable) { console_output_ = enable; }
    
    // Enable/disable file output
    void setFileOutput(bool enable) { file_output_ = enable; }
    
    // Log methods
    void log(LogLevel level, const std::string& message, const std::string& file = "", int line = 0);
    void trace(const std::string& message, const std::string& file = "", int line = 0);
    void debug(const std::string& message, const std::string& file = "", int line = 0);
    void info(const std::string& message, const std::string& file = "", int line = 0);
    void warn(const std::string& message, const std::string& file = "", int line = 0);
    void error(const std::string& message, const std::string& file = "", int line = 0);
    void fatal(const std::string& message, const std::string& file = "", int line = 0);
    
    // Log with error code
    void logError(VPNError error_code, const std::string& message, const std::string& file = "", int line = 0);
    
    // Flush logs
    void flush();
    
    // Close logger
    void close();
    
    // Get error message for error code
    static std::string getErrorMessage(VPNError error_code);
    
private:
    Logger() = default;
    ~Logger() { close(); }
    
    // Prevent copying
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    
    std::string formatMessage(LogLevel level, const std::string& message, 
                             const std::string& file, int line);
    std::string getCurrentTimestamp();
    std::string logLevelToString(LogLevel level);
    
    std::mutex mutex_;
    std::ofstream log_file_;
    LogLevel min_level_ = LogLevel::INFO;
    bool console_output_ = true;
    bool file_output_ = false;
    bool initialized_ = false;
};

// Performance timer for measuring execution time
class PerformanceTimer {
public:
    PerformanceTimer(const std::string& operation_name)
        : operation_name_(operation_name), start_time_(std::chrono::high_resolution_clock::now()) {}
    
    ~PerformanceTimer() {
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time_);
        Logger::getInstance().debug("Performance: " + operation_name_ + " took " + 
                                   std::to_string(duration.count()) + " microseconds");
    }
    
private:
    std::string operation_name_;
    std::chrono::high_resolution_clock::time_point start_time_;
};

// Error handling utilities
class ErrorHandler {
public:
    // Handle system errors (errno-based)
    static VPNError handleSystemError(const std::string& operation);
    
    // Handle Windows socket errors
#ifdef _WIN32
    static VPNError handleWinsockError(const std::string& operation);
#endif
    
    // Convert system error to VPN error
    static VPNError systemErrorToVPNError(int system_error);
    
    // Log and throw exception
    static void throwError(VPNError error_code, const std::string& message, 
                          const std::string& file = "", int line = 0);
    
    // Log error without throwing
    static void logError(VPNError error_code, const std::string& message, 
                        const std::string& file = "", int line = 0);
};

// Macros for convenient logging
#define LOG_TRACE(msg) Logger::getInstance().trace(msg, __FILE__, __LINE__)
#define LOG_DEBUG(msg) Logger::getInstance().debug(msg, __FILE__, __LINE__)
#define LOG_INFO(msg) Logger::getInstance().info(msg, __FILE__, __LINE__)
#define LOG_WARN(msg) Logger::getInstance().warn(msg, __FILE__, __LINE__)
#define LOG_ERROR(msg) Logger::getInstance().error(msg, __FILE__, __LINE__)
#define LOG_FATAL(msg) Logger::getInstance().fatal(msg, __FILE__, __LINE__)

#define LOG_ERROR_CODE(code, msg) Logger::getInstance().logError(code, msg, __FILE__, __LINE__)

#define THROW_VPN_ERROR(code, msg) ErrorHandler::throwError(code, msg, __FILE__, __LINE__)
#define LOG_VPN_ERROR(code, msg) ErrorHandler::logError(code, msg, __FILE__, __LINE__)

#define PERF_TIMER(name) PerformanceTimer _timer(name)

// Stream-style logging
class LogStream {
public:
    LogStream(LogLevel level, const std::string& file, int line)
        : level_(level), file_(file), line_(line) {}
    
    ~LogStream() {
        Logger::getInstance().log(level_, stream_.str(), file_, line_);
    }
    
    template<typename T>
    LogStream& operator<<(const T& value) {
        stream_ << value;
        return *this;
    }
    
private:
    LogLevel level_;
    std::string file_;
    int line_;
    std::stringstream stream_;
};

#define LOG_STREAM(level) LogStream(level, __FILE__, __LINE__)

#endif // LOGGER_H