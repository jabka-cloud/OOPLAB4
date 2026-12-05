#include "Loggers.h"
#include "Formatters.h"
#include <iostream>
#include <stdexcept>

ConsoleLogger::ConsoleLogger(std::shared_ptr<ILogFormatter> formatter)
    : formatter_(formatter ? std::move(formatter) : std::make_shared<TextFormatter>()) {}

void ConsoleLogger::log(const LogEvent& event) {
    if (formatter_) {
        std::cout << formatter_->format(event) << "\n";
    }
}

void ConsoleLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (formatter) formatter_ = std::move(formatter);
}

FileLogger::FileLogger(const std::string& filename, std::shared_ptr<ILogFormatter> formatter)
    : file_(filename, std::ios::app),
      filename_(filename),
      formatter_(formatter ? std::move(formatter) : std::make_shared<TextFormatter>()) {
    if (!file_.is_open()) {
        throw std::runtime_error("Не удалось открыть файл лога: " + filename);
    }
}

FileLogger::~FileLogger() {
    if (file_.is_open()) {
        file_.flush();
        file_.close();
    }
}

void FileLogger::log(const LogEvent& event) {
    if (!file_.is_open() || !formatter_) return;
    file_ << formatter_->format(event) << "\n";
    file_.flush();
    if (file_.fail()) {
        std::cerr << "[ERROR] Ошибка записи в файл лога: " << filename_ << "\n";
    }
}

void FileLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (formatter) formatter_ = std::move(formatter);
}
