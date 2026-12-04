#include "IOPluginDefs.h"
#include "IOPluginProps.h"
#include "codecs/video/vpx_vp9.h"
#include "encoder/encoder_info.h"
#include "tests_util/mock_host_api.h"
#include "video/video_encoder.h"
#include "video/video_encoder_backend.h"
#include "wrapper/host_api.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <string_view>

namespace {

constexpr std::array<std::string_view, 3> kDummyVideoEncoderInfoSupportedContainers{
    "mkv",
    "mov",
    "mp4",
};

constexpr rck::EncoderInfo kValidVideoEncoderInfo{
    .uuid =
        {
            0x8e,
            0x5f,
            0x24,
            0x41,
            0xe2,
            0x62,
            0xad,
            0x38,
            0x58,
            0x79,
            0x2f,
            0x12,
            0x58,
            0x8b,
            0x2c,
            0xd9,
        },
    .codecGroup = "Video (resolve-codecs-kit)",
    .codecName = "X264 (resolve-codecs-kit)",
    .fourCC = 'avc1',
    .encoderName = "libx264",
    .supportedContainers = kDummyVideoEncoderInfoSupportedContainers,
    .extra =
        rck::VideoEncoderExtra{
            .hwAcceleration = rck::HardwareAcceleration::None,
            .pixelFormat = rck::PixelFormat::Yuv420P,
            .hSubsampling = 2,
            .vSubsampling = 2,
            .qualityModes = rck::asInt(rck::QualityMode::CRF),
            .qp = {.min = 0, .max = 51, .defaultValue = 23},
            .bitDepth = 8,
        },
};

constexpr rck::EncoderInfo kUnknownVideoEncoderInfo{
    .uuid =
        {
            0x1a,
            0xc5,
            0xad,
            0xf7,
            0x38,
            0x5e,
            0x05,
            0x6c,
            0x19,
            0xee,
            0xaa,
            0x05,
            0x3f,
            0xd2,
            0xc6,
            0x79,
        },
    .codecGroup = "Video (resolve-codecs-kit)",
    .codecName = "Dummy (resolve-codecs-kit)",
    .fourCC = '1234',
    .encoderName = "dummy",
    .supportedContainers = kDummyVideoEncoderInfoSupportedContainers,
    .extra =
        rck::VideoEncoderExtra{
            .hwAcceleration = rck::HardwareAcceleration::None,
            .pixelFormat = rck::PixelFormat::Nv12,
            .hSubsampling = 2,
            .vSubsampling = 2,
            .qualityModes = rck::asInt(rck::QualityMode::CRF),
            .qp = {.min = 0, .max = 51, .defaultValue = 23},
            .bitDepth = 8,
        },
};

constexpr uint32_t kWidth = 64;
constexpr uint32_t kHeight = 64;
constexpr std::array<uint32_t, 2> kFrameRate{24, 1};

class VideoEncoderTestable : public rck::VideoEncoder {
 public:
  using rck::VideoEncoder::DoFlush;
  using rck::VideoEncoder::DoInit;
  using rck::VideoEncoder::DoOpen;
  using rck::VideoEncoder::DoProcess;
  using rck::VideoEncoder::VideoEncoder;
};

class VideoEncoderTest : public MockHostAPITest {
 protected:
  static void initCodecProperties(IOPlugin::HostPropertyCollectionRef& codecInfo,
                                  const rck::EncoderInfo& encoderInfo) {
    codecInfo.SetProperty(IOPlugin::pIOPropUUID, IOPlugin::propTypeUInt8, encoderInfo.uuid.data(),
                          static_cast<int>(encoderInfo.uuid.size()));

    codecInfo.SetProperty(IOPlugin::pIOPropName, IOPlugin::propTypeString,
                          encoderInfo.codecName.data(),
                          static_cast<int>(encoderInfo.codecName.size()));

    uint32_t fourCC{encoderInfo.fourCC};
    codecInfo.SetProperty(IOPlugin::pIOPropFourCC, IOPlugin::propTypeUInt32, &fourCC, 1);

    uint32_t mediaVideo{IOPlugin::MediaType::mediaVideo};
    codecInfo.SetProperty(IOPlugin::pIOPropMediaType, IOPlugin::propTypeUInt32, &mediaVideo, 1);

    uint32_t direction{IOPlugin::CodecDirection::dirEncode};
    codecInfo.SetProperty(IOPlugin::pIOPropCodecDirection, IOPlugin::propTypeUInt32, &direction, 1);
  }

  static void initBufferProperties(IOPlugin::HostBufferRef& buffer) {
    buffer.SetProperty(IOPlugin::pIOPropWidth, IOPlugin::propTypeUInt32, &kWidth, 1);
    buffer.SetProperty(IOPlugin::pIOPropHeight, IOPlugin::propTypeUInt32, &kHeight, 1);
    buffer.SetProperty(IOPlugin::pIOPropFrameRate, IOPlugin::propTypeUInt32, kFrameRate.data(),
                       static_cast<int>(kFrameRate.size()));
  }
};

TEST_F(VideoEncoderTest, VideoEncoderInitTestIsSuccess) {
  int dummy{};
  IOPlugin::HostPropertyCollectionRef codecInfo{&dummy};

  ASSERT_TRUE(codecInfo.IsValid());
  initCodecProperties(codecInfo, kValidVideoEncoderInfo);

  VideoEncoderTestable encoder{kValidVideoEncoderInfo};
  IOPlugin::HostBufferRef buffer{false};
  initBufferProperties(buffer);

  EXPECT_EQ(encoder.DoInit(&codecInfo), IOPlugin::errNone);
  EXPECT_EQ(encoder.DoOpen(&buffer), IOPlugin::errNone);
}

TEST_F(VideoEncoderTest, VideoEncoderInitTestFailsOnWrongCodec) {
  int dummy{};
  IOPlugin::HostPropertyCollectionRef codecInfo{&dummy};

  ASSERT_TRUE(codecInfo.IsValid());
  initCodecProperties(codecInfo, kUnknownVideoEncoderInfo);

  VideoEncoderTestable encoder{kUnknownVideoEncoderInfo};
  IOPlugin::HostBufferRef buffer{false};
  initBufferProperties(buffer);

  EXPECT_EQ(encoder.DoInit(&codecInfo), IOPlugin::errNone);
  EXPECT_NE(encoder.DoOpen(&buffer), IOPlugin::errNone);
}

TEST_F(VideoEncoderTest, VideoEncoderVp9InitAndOpenSuccess) {
  int dummy{};
  IOPlugin::HostPropertyCollectionRef codecInfo{&dummy};

  ASSERT_TRUE(codecInfo.IsValid());
  initCodecProperties(codecInfo, rck::encoders::kLibVpxVp9Info);

  VideoEncoderTestable encoder{rck::encoders::kLibVpxVp9Info};
  IOPlugin::HostBufferRef buffer{false};
  initBufferProperties(buffer);

  EXPECT_EQ(encoder.DoInit(&codecInfo), IOPlugin::errNone);
  EXPECT_EQ(encoder.DoOpen(&buffer), IOPlugin::errNone);
}

} // namespace
