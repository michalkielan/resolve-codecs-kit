constexpr uint32_t operator""_fourcc(const char* s, std::size_t) {
  return (static_cast<uint32_t>(s[0]) << 24) | (static_cast<uint32_t>(s[1]) << 16) |
         (static_cast<uint32_t>(s[2]) << 8) | (static_cast<uint32_t>(s[3]));
}

.fourCC = "aac "_fourcc,
