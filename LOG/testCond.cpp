#include "Log.hpp"

#include <string>

int main() {
  Logmodule::Logger logger;

  logger.EnableConsoleLogStrategy();
  logger.Debug("main.cpp", __LINE__) << "调试信息：" << 123;
  logger.Info("main.cpp", __LINE__) << "程序启动成功";

  logger.EnableFileLogStrategy();
  logger.Warning("main.cpp", __LINE__) << "jinggaojinggao";
  logger.Error("main.cpp", __LINE__) << "操作失败，错误码：" << 404;

  return 0;
}