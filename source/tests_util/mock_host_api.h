#pragma once
#include "IOPluginDefs.h"
#include "wrapper/host_api.h"
#include <gtest/gtest.h>
#include <unordered_map>
#include <vector>

struct MockProperty {
  IOPlugin::PropertyType type;
  std::vector<uint8_t> data;
};

class MockHostAPI {
 public:
  static MockHostAPI& instance() {
    static MockHostAPI inst;
    return inst;
  }

  void clear() {
    properties_.clear();
  }

  std::unordered_map<std::string, MockProperty> properties_;

  static IOPlugin::StatusCode HandleMessage(IOPlugin::MessageID p_MsgID, ...);

  static IOPlugin::APIContext createApi();
};

class MockHostAPITest : public ::testing::Test {
 protected:
  void SetUp() override {
    MockHostAPI::instance().clear();
    const auto api = MockHostAPI::createApi();
    SetHostAPI(&api);
  }

  void TearDown() override {
    MockHostAPI::instance().clear();
  }
};
