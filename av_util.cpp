#include "av_util.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/buffer.h>
}

void AVBufferRefDeleter::operator()(AVBufferRef* bufferRef) const noexcept {
  av_buffer_unref(&bufferRef);
}

void AVCodecContextDeleter::operator()(AVCodecContext* codecContext) const noexcept {
  avcodec_free_context(&codecContext);
}

void AVFrameDeleter::operator()(AVFrame* frame) const noexcept {
  av_frame_free(&frame);
}

void AVPacketDeleter::operator()(AVPacket* packet) const noexcept {
  av_packet_free(&packet);
}
