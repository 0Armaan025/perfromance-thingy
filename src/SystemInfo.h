#pragma once
#include <string>
#include <vector>

class SystemInfo {
public:
  SystemInfo() = default;

  std::string getCPUModel();
  int getCPUCoreCount();
  int getTotalRAMMB();
  int getFreeRAMMB();
  int getProcessMemoryMB();

  std::vector<int> getRunningPIDs();
  std::string getProcessName(int pid);
  static double getProcessMemoryMB(int pid);

private:
  std::string readFileLineByLine(const std::string &path);
  // afterall, im not skillful enough to direclty read uisng some sdvanced apis,
  // i'll have to go with a workaround
};
