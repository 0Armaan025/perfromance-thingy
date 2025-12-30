#include "SystemInfo.h"
#include <fstream>
// file handling
#include <cctype>   //isdigit checking
#include <cstdlib>  // atoi string to integer conversion / parsing
#include <dirent.h> // to open/close diredctory
#include <sstream>

std::string SystemInfo::readFileLineByLine(const std::string &path) {
  std::ifstream file(path);

  if (!file.is_open())
    return "";

  std::stringstream ss;

  std::string line;

  while (std::getline(file, line)) {
    ss << line << "\n";
  }

  return ss.str();
}

std::string SystemInfo::getCPUModel() {
  std::ifstream file("/proc/cpuinfo");
  std::string line;
  while (std::getline(file, line)) {
    if (line.find("model name") != std::string::npos) {
      // line is like: "model name : Intel(R) Core(TM) i5-8250U CPU @ 1.60GHz"
      auto pos = line.find(":");
      if (pos != std::string::npos)
        return line.substr(pos + 2); // skip ": "
    }
  }
  return "Unknown CPU";
}
int SystemInfo::getCPUCoreCount() {
  std::ifstream file("/proc/cpuinfo");
  int cores = 0;
  std::string line;
  while (std::getline(file, line)) {
    if (line.find("processor") != std::string::npos)
      cores++;
  }
  return cores > 0 ? cores : 1;
}
int SystemInfo::getTotalRAMMB() {
  std::ifstream file("/proc/meminfo");
  std::string line;
  while (std::getline(file, line)) {
    if (line.find("MemTotal") != std::string::npos) {
      std::stringstream ss(line);
      std::string key;
      int kb;
      ss >> key >> kb;
      return kb / 1024; // MB
    }
  }
  return -1;
}

int SystemInfo::getFreeRAMMB() {
  std::ifstream file("/proc/meminfo");
  std::string line;
  while (std::getline(file, line)) {
    if (line.find("MemAvailable") != std::string::npos) {
      std::stringstream ss(line);
      std::string key;
      int kb;
      ss >> key >> kb;
      return kb / 1024; // MB
    }
  }
  return -1;
}

// writing here co i'll forget later, we are gonna get /proc/1234/status = for
// state and vmRss (memroy used) and /proc/1234/comm = name of process

int SystemInfo::getProcessMemoryMB() {
  std::ifstream file("/proc/self/status");
  std::string line;
  while (std::getline(file, line)) {
    if (line.find("VmRSS") != std::string::npos) {
      std::stringstream ss(line);
      std::string key, unit;
      int kb;
      ss >> key >> kb >> unit;
      return kb / 1024; // MB
    }
  }
  return -1;
}

std::vector<int> SystemInfo::getRunningPIDs() {
  std::vector<int> pids;

  DIR *dir = opendir("/proc");

  if (!dir) {
    return pids;
    // empty ofc
  }

  struct dirent *entry;

  while ((entry = readdir(dir)) != nullptr) {
    const char *name = entry->d_name;

    // checking no if
    //
    bool isNumeric = true;

    for (int i = 0; name[i] != '\0'; i++) {
      // in c, this tells the string has ended so if we reach the end, it's
      // actually THE END
      if (!std::isdigit(name[i])) {
        isNumeric = false;
        break;
      }
    }

    if (isNumeric) {
      int pid = std::atoi(name);
      pids.push_back(pid);
    }
  }

  closedir(dir);

  return pids;
}

std::string SystemInfo::getProcessName(int pid) {
  std::string path = "/proc/" + std::to_string(pid) + "/status";
  std::ifstream file(path);

  if (!file.is_open()) {
    return "unknown";
  }

  std::string line;
  while (std::getline(file, line)) {
    if (line.rfind("Name:", 0) == 0) {
      // "Name:\tfirefox"
      std::istringstream iss(line);
      std::string key, value;
      iss >> key >> value;
      return value;
    }
  }

  return "unknown";
}

double SystemInfo::getProcessMemoryMB(int pid) {
  std::string path = "/proc/" + std::to_string(pid) + "/status";
  std::ifstream file(path);

  if (!file.is_open())
    return 0.0;

  std::string line;
  while (std::getline(file, line)) {
    if (line.find("VmRSS:") == 0) {
      // Extract digits only
      std::string number;
      for (char c : line) {
        if (std::isdigit(c))
          number += c;
      }

      if (!number.empty()) {
        long kb = std::stol(number);
        return kb / 1024.0;
      }
    }
  }

  return 0.0;
}
