// test_aac_encoder.cpp
#include <cmath>
#include <cstdint>
#include <dlfcn.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <vector>

#include "audio_encoder.h"
#include "wrapper/host_api.h"
#include "wrapper/plugin_api.h"

using ::testing::_;
using ::testing::Return;

using namespace IOPlugin;

// TEST(AudioEncoderTest, DoProcessTest) {
//   AudioEncoder encoder;
//   HostBufferRef buf;
//   buf.Resize(1024);
//
//   EXPECT_EQ(encoder.DoInit(nullptr), errNone);
//   EXPECT_EQ(encoder.DoOpen(&buf), errNone);
//   EXPECT_EQ(encoder.DoProcess(&buf), errNone);
// }
