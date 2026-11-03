// test_aac_encoder.cpp
#include <dlfcn.h>
#include <gtest/gtest.h>
#include <string_view>

#include "IOPluginDefs.h"
#include "IOPluginProps.h"
#include "audio/audio_encoder.h"
#include "tests_util/mock_host_api.h"
#include "wrapper/host_api.h"

using namespace IOPlugin;
using namespace rck;

constexpr const std::array<std::string_view, 3> kDummyAudioEncoderInfoSupportedContainers = {
    "m4a", "mkv", "mov"};

constexpr const EncoderInfo kDummyAudioEncoderInfo = {
    .uuid = {0xd8, 0x96, 0xc5, 0xd3, 0xfa, 0x02, 0x8c, 0x81, 0xb3, 0x6d, 0x20, 0x4e, 0x1e, 0x31,
             0xd2, 0x0f},
    .codecGroup = "Audio (resolve-codecs-kit)",
    .codecName = "Aac (resolve-codecs-kit)",
    .fourCC = 'aac ',
    .encoderName = "aac",
    .supportedContainers = kDummyAudioEncoderInfoSupportedContainers,
    .extra =
        AudioEncoderExtra{
            .defaultBitRateBps = 128000,
            .sampleFormat = AudioSampleFormat::FloatPlanar,
            .supportedAfterBurner = false,
            .supportedDithering = false,
        },
};

constexpr const EncoderInfo kUnknownAudioEncoderInfo = {
    .uuid = {0x1a, 0xc5, 0xad, 0xf7, 0x38, 0x5e, 0x05, 0x6c, 0x19, 0xee, 0xaa, 0x05, 0x3f, 0xd2,
             0xc6, 0x79},
    .codecGroup = "Audio (resolve-codecs-kit)",
    .codecName = "Dummy (resolve-codecs-kit)",
    .fourCC = '1234',
    .encoderName = "dummy",
    .supportedContainers = kDummyAudioEncoderInfoSupportedContainers,
    .extra =
        AudioEncoderExtra{
            .defaultBitRateBps = 128000,
            .sampleFormat = AudioSampleFormat::FloatPlanar,
            .supportedAfterBurner = false,
            .supportedDithering = false,
        },
};

class AudioEncoderTestable : public AudioEncoder {
 public:
  using AudioEncoder::AudioEncoder;
  using AudioEncoder::DoFlush;
  using AudioEncoder::DoInit;
  using AudioEncoder::DoOpen;
  using AudioEncoder::DoProcess;
};

class AudioEncoderTest : public MockHostAPITest {
 protected:
  void SetUp() override {
    MockHostAPITest::SetUp();
  }

  void initCodecProperties(HostPropertyCollectionRef& codecInfo, const EncoderInfo& encoderInfo) {
    codecInfo.SetProperty(pIOPropUUID, propTypeUInt8, encoderInfo.uuid.data(),
                          encoderInfo.uuid.size());

    codecInfo.SetProperty(pIOPropName, propTypeString, encoderInfo.codecName.data(),
                          encoderInfo.codecName.size());

    uint32_t fourCC = encoderInfo.fourCC;
    codecInfo.SetProperty(pIOPropFourCC, propTypeUInt32, &fourCC, 1);

    uint32_t mediaAudioVal = MediaType::mediaAudio;
    codecInfo.SetProperty(pIOPropMediaType, propTypeUInt32, &mediaAudioVal, 1);

    uint32_t dirEncodeVal = CodecDirection::dirEncode;
    codecInfo.SetProperty(pIOPropCodecDirection, propTypeUInt32, &dirEncodeVal, 1);
    uint32_t numChannels = 2;
    codecInfo.SetProperty(pIOPropNumChannels, propTypeUInt32, &numChannels, 1);

    uint32_t bitDepth = 24;
    codecInfo.SetProperty(pIOPropBitDepth, propTypeUInt32, &bitDepth, 1);

    uint8_t isFloat = 0;
    codecInfo.SetProperty(pIOPropIsFloat, propTypeUInt8, &isFloat, 1);

    uint32_t sampleRate = 48000;
    codecInfo.SetProperty(pIOPropSamplingRate, propTypeUInt32, &sampleRate, 1);
  }
};

TEST_F(AudioEncoderTest, AudioEncoderInitTestIsSuccess) {
  int dummy = 0;
  HostPropertyCollectionRef codecInfo(reinterpret_cast<ObjectRef>(&dummy));

  ASSERT_TRUE(codecInfo.IsValid());

  initCodecProperties(codecInfo, kDummyAudioEncoderInfo);

  AudioEncoderTestable encoder{kDummyAudioEncoderInfo};
  HostBufferRef buf;
  buf.Resize(1024);

  EXPECT_EQ(encoder.DoInit(&codecInfo), errNone);
  EXPECT_EQ(encoder.DoOpen(&buf), errNone);
}

TEST_F(AudioEncoderTest, AudioEncoderInitTestFailsOnWrongCodec) {
  int dummy = 0;
  HostPropertyCollectionRef codecInfo(reinterpret_cast<ObjectRef>(&dummy));

  ASSERT_TRUE(codecInfo.IsValid());

  initCodecProperties(codecInfo, kUnknownAudioEncoderInfo);

  AudioEncoderTestable encoder{kUnknownAudioEncoderInfo};
  HostBufferRef buf;
  buf.Resize(1024);

  EXPECT_NE(encoder.DoInit(&codecInfo), errNone);
}
