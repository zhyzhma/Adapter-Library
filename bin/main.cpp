#include <iostream>
#include <fstream>
#include <vector>

#include <processing.h>

/*
Программа считает частоту слов, встречающихся во всех файлах в директории 
и выводит итоговую статистику в консоль
*/

struct Department {
  std::string name;

  bool operator==(const Department& other) const = default;
};

std::expected<Department, std::string> ParseDepartment(const std::string& str) {
  if (str.empty()) {
      return std::unexpected("Department name is empty");
  }
  if (str.contains(' ')) {
      return std::unexpected("Department name contains space");
  }
  return Department{str};
}

int main(int argc, char **argv) {
  if(argc != 2) return 1;
  
  bool recursive = false;
  Dir(argv[1], recursive) 
    | Filter([](const std::filesystem::path& p){ return p.extension() == ".txt"; })
    | OpenFiles()
    | Split("\n ,.;")
    | Transform(
        [](std::string token) { 
            std::transform(token.begin(), token.end(), token.begin(), [](char c){return std::tolower(c);});
            return token;
        })
    | AggregateByKey(
        0uz, 
        [](const std::string&, size_t& count) { ++count;},
        [](const std::string& token) { return token;}
      )
    | Transform([](const std::pair<std::string, size_t>& stat) { return std::format("{} - {}", stat.first, stat.second);})
    | Out(std::cout);
  return 0;
}
