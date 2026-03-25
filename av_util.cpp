#include "av_util.h"

extern "C" {
#include <libavcodec/avcodec.h>
}

void AVFrameDeleter::operator()(AVFrame* frame) const noexcept {
  av_frame_free(&frame);
}

void AVPacketDeleter::operator()(AVPacket* packet) const noexcept {
  av_packet_free(&packet);
}

void AVCodecContextDeleter::operator()(AVCodecContext* codecContext) const noexcept {
  avcodec_free_context(&codecContext);
}
