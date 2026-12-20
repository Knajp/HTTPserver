#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>

namespace fs = std::filesystem;

std::string generateIndex() {
  std::ifstream file("index.php", std::ios::binary);
  if (!file)
    return "err";

  return std::string(std::istreambuf_iterator<char>(file),
                     std::istreambuf_iterator<char>());
}

std::string readHTML(const std::string &filename) {
  std::ifstream file;
  if(fs::exists("subsites" + filename + ".html"))
    file = std::ifstream("subsites" + filename + ".html", std::ios::binary);
  else if(fs::exists("subsites" + filename + ".php"))
    file = std::ifstream("subsites" + filename + ".php", std::ios::binary);

  if (!file)
    return "nf";

  return std::string(std::istreambuf_iterator<char>(file),
                     std::istreambuf_iterator<char>());
}

std::string serveFile(const std::string filename) {
  std::cout << "CLIENT REQUEST: " << filename << "\n";

  std::ifstream file;
  
  bool found = false;
  for(const std::string& dir : {".", "subsites"})
  {
    auto path = dir + "/" + filename;
    if(fs::exists(path))
    {
      file.open(path);
      found = true;
      break;
    }
  }

  if(!found) return "nf";
  return std::string(std::istreambuf_iterator<char>(file),
                     std::istreambuf_iterator<char>());
}
