#pragma once

#include <string>

#include <nlohmann/json.hpp>

#include "io/Config.h"

namespace ca {

class JsonLoader {
 public:
  static Config from_file(const std::string& path);
  static Config from_string(const std::string& json_text);

 private:
  static Config from_json(const nlohmann::json& doc);
};

}  // namespace ca
