#pragma once

#include "wrapper/plugin_api.h"

#include <memory>

using namespace IOPlugin;
class UIAudioSettingsController;

class AudioEncoder : public IPluginCodecRef {
 public:
  static const uint8_t kUUID[];

 public:
  AudioEncoder();
  ~AudioEncoder();

  static StatusCode registerCodecs(HostListRef* p_pList);
  static StatusCode getEncoderSettings(HostPropertyCollectionRef* p_pValues,
                                       HostListRef* p_pSettingsList);

 protected:
  void DoFlush() override;
  StatusCode DoInit(HostPropertyCollectionRef* p_pProps) override;
  StatusCode DoOpen(HostBufferRef* p_pBuff) override;
  StatusCode DoProcess(HostBufferRef* p_pBuff) override;

 private:
  std::unique_ptr<UIAudioSettingsController> uiSettingsController_;
  HostCodecConfigCommon commonProps_;
};
