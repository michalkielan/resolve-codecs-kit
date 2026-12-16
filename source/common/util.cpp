#include "common/util.h"

#include <format>

namespace rck::util {

std::string uuidToHex(std::span<const uint8_t> uuid) {
  std::string result;
  result.reserve(uuid.size() * 2);
  for (const uint8_t byte : uuid) {
    result += std::format("{:02x}", byte);
  }
  return result;
}

} // namespace rck::util