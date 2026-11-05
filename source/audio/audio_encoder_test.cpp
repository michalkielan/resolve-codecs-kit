#include "IOPluginDefs.h"
#include "IOPluginProps.h"
#include "audio/audio_encoder.h"
#include "encoder/encoder_info.h"
#include "tests_util/mock_host_api.h"
#include "wrapper/host_api.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace {

constexpr std::array<std::string_view, 3> kDummyAudioEncoderInfoSupportedContainers = {
    "m4a",
    "mkv",
    "mov",
};

constexpr rck::EncoderInfo kDummyAudioEncoderInfo = {
    .uuid =
        {
            0xd8,
            0x96,
            0xc5,
            0xd3,
            0xfa,
            0x02,
            0x8c,
            0x81,
            0xb3,
            0x6d,
            0x20,
            0x4e,
            0x1e,
            0x31,
            0xd2,
            0x0f,
        },
    .codecGroup = "Audio (resolve-codecs-kit)",
    .codecName = "Aac (resolve-codecs-kit)",
    .fourCC = 'aac ',
    .encoderName = "aac",
    .supportedContainers = kDummyAudioEncoderInfoSupportedContainers,
    .extra =
        rck::AudioEncoderExtra{
            .defaultBitRateBps = 128000,
            .sampleFormat = rck::AudioSampleFormat::FloatPlanar,
            .supportedAfterBurner = false,
            .supportedDithering = false,
        },
};

constexpr rck::EncoderInfo kUnknownAudioEncoderInfo = {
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
    .codecGroup = "Audio (resolve-codecs-kit)",
    .codecName = "Dummy (resolve-codecs-kit)",
    .fourCC = '1234',
    .encoderName = "dummy",
    .supportedContainers = kDummyAudioEncoderInfoSupportedContainers,
    .extra =
        rck::AudioEncoderExtra{
            .defaultBitRateBps = 128000,
            .sampleFormat = rck::AudioSampleFormat::FloatPlanar,
            .supportedAfterBurner = false,
            .supportedDithering = false,
        },
};

constexpr uint32_t kChannelCount = 2;
constexpr uint32_t kBitDepth = 24;
constexpr uint32_t kSampleRate = 48000;
constexpr size_t kBufferSize = 1024;

class AudioEncoderTestable : public rck::AudioEncoder {
 public:
  using rck::AudioEncoder::AudioEncoder;
  using rck::AudioEncoder::DoFlush;
  using rck::AudioEncoder::DoInit;
  using rck::AudioEncoder::DoOpen;
  using rck::AudioEncoder::DoProcess;
};

class AudioEncoderTest : public MockHostAPITest {
 protected:
  static void initCodecProperties(IOPlugin::HostPropertyCollectionRef& codecInfo,
                                  const rck::EncoderInfo& encoderInfo) {
    codecInfo.SetProperty(IOPlugin::pIOPropUUID, IOPlugin::propTypeUInt8, encoderInfo.uuid.data(),
                          static_cast<int>(encoderInfo.uuid.size()));

    codecInfo.SetProperty(IOPlugin::pIOPropName, IOPlugin::propTypeString,
                          encoderInfo.codecName.data(),
                          static_cast<int>(encoderInfo.codecName.size()));

    uint32_t fourCC = encoderInfo.fourCC;
    codecInfo.SetProperty(IOPlugin::pIOPropFourCC, IOPlugin::propTypeUInt32, &fourCC, 1);

    uint32_t mediaAudioVal = IOPlugin::MediaType::mediaAudio;
    codecInfo.SetProperty(IOPlugin::pIOPropMediaType, IOPlugin::propTypeUInt32, &mediaAudioVal, 1);

    uint32_t dirEncodeVal = IOPlugin::CodecDirection::dirEncode;
    codecInfo.SetProperty(IOPlugin::pIOPropCodecDirection, IOPlugin::propTypeUInt32, &dirEncodeVal,
                          1);
    uint32_t numChannels = kChannelCount;
    codecInfo.SetProperty(IOPlugin::pIOPropNumChannels, IOPlugin::propTypeUInt32, &numChannels, 1);

    uint32_t bitDepth = kBitDepth;
    codecInfo.SetProperty(IOPlugin::pIOPropBitDepth, IOPlugin::propTypeUInt32, &bitDepth, 1);

    uint8_t isFloat = 0;
    codecInfo.SetProperty(IOPlugin::pIOPropIsFloat, IOPlugin::propTypeUInt8, &isFloat, 1);

    uint32_t sampleRate = kSampleRate;
    codecInfo.SetProperty(IOPlugin::pIOPropSamplingRate, IOPlugin::propTypeUInt32, &sampleRate, 1);
  }
};

TEST_F(AudioEncoderTest, AudioEncoderInitTestIsSuccess) {
  int dummy = 0;
  IOPlugin::HostPropertyCollectionRef codecInfo(&dummy);

  ASSERT_TRUE(codecInfo.IsValid());

  initCodecProperties(codecInfo, kDummyAudioEncoderInfo);

  AudioEncoderTestable encoder{kDummyAudioEncoderInfo};
  IOPlugin::HostBufferRef buf{false};
  buf.Resize(kBufferSize);

  EXPECT_EQ(encoder.DoInit(&codecInfo), IOPlugin::errNone);
  EXPECT_EQ(encoder.DoOpen(&buf), IOPlugin::errNone);
}

TEST_F(AudioEncoderTest, AudioEncoderInitTestFailsOnWrongCodec) {
  int dummy = 0;
  IOPlugin::HostPropertyCollectionRef codecInfo(&dummy);

  ASSERT_TRUE(codecInfo.IsValid());

  initCodecProperties(codecInfo, kUnknownAudioEncoderInfo);

  AudioEncoderTestable encoder{kUnknownAudioEncoderInfo};
  IOPlugin::HostBufferRef buf{false};
  buf.Resize(kBufferSize);

  EXPECT_NE(encoder.DoInit(&codecInfo), IOPlugin::errNone);
}

} // namespace
