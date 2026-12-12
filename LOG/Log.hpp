#ifndef __LOG_HPP__
#define __LOG_HPP__

#include "Mutex.hpp"
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <sched.h>
#include <sstream>
#include <string>
#include <unistd.h>

namespace Logmodule {
using namespace MutexModule;

const std::string gsep = "\r\n";

class LogStrategy {
public:
  ~LogStrategy() = default;

  virtual void SyncLog(const std::string &message) = 0;
};

// 打印子类的策略

class ConsoleLogStrategy : public LogStrategy {
public:
  ConsoleLogStrategy() = default;

  void SyncLog(const std::string &message) override {
    LockGuard lock(_mutex);
    std::cout << message << std::endl;
  }
  ~ConsoleLogStrategy() = default;

private:
  Mutex _mutex;
};

// 子类打印日志的策略:子类

const std::string defaultpath = "./log";
const std::string defaultfile = "mylog";
class FileLogStrategy : public LogStrategy {
public:
    FileLogStrategy(const std::string &path = defaultpath,
                  const std::string &file = defaultfile)
      : _path(path), _file(file) 
    {
        LockGuard lock(_mutex);
        if(std::filesystem::exists(_path))
        {
            return;
        }
        try
        {
            std::filesystem::create_directories(_path);
        }
        catch(const std::filesystem::filesystem_error& e)
        {
            std::cerr << e.what() << '\n';
        }
    }

    void SyncLog(const std::string &message) override 
    {
        LockGuard lock(_mutex);
        // std::string filename = _path + "/" + _file;
        std::string filename = _path + (_path.back() == '/' ? "" : "/") + _file;
        std::ofstream out(filename, std::ios::app);
        if(!out.is_open())
        {
            return;
        }
        out << message << gsep;
        out.close();
    }
    ~FileLogStrategy() = default;

  

private:
  std::string _path; // 日志的路径
  std::string _file; // 日志的文件本身
  Mutex _mutex;
};

    enum class LogLevel {
        DEBUG = 0,
        INFO,
        WARNING,
        ERROR,
        FATAL
    };
    std::string Level2Str(LogLevel level)
    {
        switch(level)
        {
            case LogLevel::DEBUG:
                return "DEBUG";
            case LogLevel::INFO:
                return "INFO";
            case LogLevel::WARNING:
                return "WARNING";
            case LogLevel::ERROR:
                return "ERROR";
            case LogLevel::FATAL:
                return "FATAL";
            default:
                return "UNKNOWN";
        }
    }

    std::string GetTimeStamp()
    {
        time_t current_time = time(nullptr);
        struct tm curr_tm;
        localtime_r(&current_time, &curr_tm);
        char buffer[128];
        snprintf(buffer,sizeof(buffer),"%04d-%02d-%02d %02d:%02d:%02d",
                 curr_tm.tm_year + 1900,
                 curr_tm.tm_mon + 1,
                 curr_tm.tm_mday,
                 curr_tm.tm_hour,
                 curr_tm.tm_min,
                 curr_tm.tm_sec);
        return buffer;
    }

    class Logger
    {
        public:
        Logger()
        {
            EnableConsoleLogStrategy();
        }
        void EnableFileLogStrategy()
        {
            _fflush_strategy = std::make_unique<FileLogStrategy>();
        }
        void EnableConsoleLogStrategy()
        {
            _fflush_strategy = std::make_unique<ConsoleLogStrategy>();
        }
        //一条日志
        class LogMessage
        {
            public:
            LogMessage(LogLevel level, const std::string &src_name, int line_number, Logger &logger)
            :_curr_time(GetTimeStamp()),
            _level(level),
            _pid(getpid()),
            _src_name(src_name),
            _line_number(line_number),
            _logger(logger)
            {
                std::stringstream ss;
                ss << "[" << _curr_time << "]"
                   << "[" << Level2Str(_level) << "]"
                   << "[pid:" << _pid << "]"
                   << "[" << _src_name << ":" << _line_number << "]"
                   << " ";
                _loginfo = ss.str();

            }
               
        template<typename T>
        LogMessage& operator << (const T& value)
            {
                std::stringstream ss;
                ss << value;
                _loginfo += ss.str();
                return *this;
            }

            ~LogMessage()
            {
                if(_logger._fflush_strategy)
                {
                    _logger._fflush_strategy->SyncLog(_loginfo);
                }
            }
               
        private:
        std::string _curr_time;
        LogLevel _level;
        pid_t   _pid;
        std::string _src_name;
        int _line_number;
        std::string _loginfo;
        Logger &_logger;
        

        };
       std::unique_ptr<LogStrategy> _fflush_strategy;

        public:
        LogMessage Debug(const std::string &src_name, int line_number)
        {
            return LogMessage(LogLevel::DEBUG, src_name, line_number, *this);
        }

        LogMessage Info(const std::string &src_name, int line_number)
        {
            return LogMessage(LogLevel::INFO, src_name, line_number, *this);
        }

        LogMessage Warning(const std::string &src_name, int line_number)
        {
            return LogMessage(LogLevel::WARNING, src_name, line_number, *this);
        }

        LogMessage Error(const std::string &src_name, int line_number)
        {
            return LogMessage(LogLevel::ERROR, src_name, line_number, *this);
        }

        LogMessage Fatal(const std::string &src_name, int line_number)
        {
            return LogMessage(LogLevel::FATAL, src_name, line_number, *this);
        }
    };
} // namespace Logmodule

#endif