#pragma once

#include <memory>

#include "wrapper/plugin_api.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/imgutils.h>
}

using namespace IOPlugin;

// fwd decl
struct x264_t;
struct x264_param_t;
class UISettingsController;

class X264Encoder : public IPluginCodecRef {
 public:
  static const uint8_t kUUID[];

 public:
  X264Encoder();
  ~X264Encoder();

  static StatusCode RegisterCodecs(HostListRef* hostList);
  static StatusCode GetEncoderSettings(HostPropertyCollectionRef* hostProps,
                                       HostListRef* hostSettings);

  bool IsNeedNextPass() override {
    return (isMultiPass_ && (passesDone_ < 2));
  }

  bool IsAcceptingFrame(int64_t p_PTS) override {
    // accepts every frame in multipass, PTS is the frame number in track fps
    // return false after all passes finished
    return (isMultiPass_ && (passesDone_ < 3));
  }

 protected:
  virtual void DoFlush() override;
  virtual StatusCode DoInit(HostPropertyCollectionRef* p_pProps) override;
  virtual StatusCode DoOpen(HostBufferRef* p_pBuff) override;
  virtual StatusCode DoProcess(HostBufferRef* p_pBuff) override;

 private:
  void SetupContext(bool p_IsFinalPass);

 private:
  x264_t* context_;
  int colorModel_;
  std::unique_ptr<UISettingsController> uiSettingsController_;
  HostCodecConfigCommon hostCodecsConfigCommon_;

  bool isMultiPass_;
  uint32_t passesDone_;
  StatusCode statusCode_;
};
