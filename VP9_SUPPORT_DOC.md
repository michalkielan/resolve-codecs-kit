# VP9 MOV Configuration Failure

## Summary

VP9 encoding completes in DaVinci Resolve, but the resulting `.mov` file cannot
be opened by FFmpeg. The immediate failure is an invalid `vpcC` (VP Codec
Configuration) box in the video sample description. The box declares a total
size of 12 bytes, which leaves only four bytes of payload after the standard
eight-byte atom header. Those four bytes are the FullBox version and flags:

```text
00 00 00 0c  76 70 63 43  01 00 00 00
| size = 12 |  type=vpcC | version/flags |
```

The VP9 configuration record needs additional fields after the FullBox
version/flags: profile, level, bit depth/chroma/range, color primaries,
transfer characteristics, matrix coefficients, and the codec-initialization
data length. In the observed output those fields are absent. FFmpeg therefore
reports `Empty VP Codec Configuration box`, fails to read the MOV header, and
rejects the file.

The encoder itself is producing VP9 frames. The remaining failure is at the
Resolve MOV-muxing boundary: Resolve's muxer is not receiving a usable pixel
format for its VP9 track, and writes an incomplete configuration box.

## Evidence

### MOV atom inspection

All renders have the same malformed atom:

- The first `vpcC` occurs at byte offset 891512.
- Its declared atom size is 12 bytes.
- The atom has only the four-byte payload `01 00 00 00`.
- `ffprobe` rejects the file with `Empty VP Codec Configuration box`.

FFmpeg fails on the first atom. This demonstrates that Resolve appends
the typed cookie rather than using it to replace or repair its automatically
generated atom. A correctly formed second atom does not make the sample
description valid while the malformed first one remains.

### Encoder and host logs

The logs show that the plugin is running the intended VP9 encoder and produces
all 39 frames.

- The plugin's FFmpeg encoder context reports `codec_id=166` and
  `pix_fmt=0`; in this FFmpeg build, format 0 is `AV_PIX_FMT_YUV420P`.
- Its expected pixel format is also 0.
- The codec registration reports FourCC `vp09`, color model 7 (`clrYUVp`),
  horizontal and vertical subsampling 2, and bit depth 8.
- Property writes at registration, codec open, and the first encoded packet
  report status 0.
- Resolve's MOV muxer still emits two warnings:
  `Unsupported pixel format (-1)`.
- Encoding finishes, but the output contains the same incomplete `vpcC`.

The important distinction is that the logged `AVCodecContext` belongs to the
plugin's FFmpeg encoder. The `[mov]` warning comes from Resolve's muxing path
and describes its track parameters, not that encoder context. The evidence
shows the plugin has YUV420P configured while the muxer-side pixel format
remains unknown (`-1`).

## Likely failure mechanism

The available evidence strongly indicates that Resolve's MOV writer attempts
to generate `vpcC` from its own VP9 track parameters. Its muxer-side pixel
format is `AV_PIX_FMT_NONE` (`-1`), so it cannot determine bit depth and chroma
subsampling. The resulting atom contains only the FullBox prefix instead of
the complete VP9 configuration.

This matches the warning emitted at the end of each export. FFmpeg's MOV VP9
configuration writer needs a valid codec-parameter pixel format to derive
these fields. The plugin correctly sets its own encoder context's `pix_fmt`,
but Resolve does not appear to copy that value into the separate
`AVCodecParameters` used by its muxer.

The plugin has tried passing color model, subsampling, and bit-depth properties
at codec registration, during codec open, and on the first encoded packet. The
host API reports successful property writes, but that success only confirms
the host accepted the property calls; it does not prove that the MOV muxer
translates them into `AVCodecParameters.format`.

## Experiments and conclusions

### Set the plugin encoder pixel format

The plugin explicitly sets `codecContext_->pix_fmt` to the format selected by
the VP9 codec definition (`AV_PIX_FMT_YUV420P`). The encoder log confirms this
is effective. It does not repair the MOV atom, because Resolve's muxer uses a
separate track-parameter object.

### Supply a VP9 cookie

An eight-byte VP9 configuration payload with cookie type zero was ignored for
the purpose of constructing the automatic box. A full 12-byte record with
cookie type `vpcC` was appended as a second atom. The first, malformed
auto-generated atom remained, so this is not a viable fix by itself.

The current implementation omits the manual VP9 cookie to avoid emitting a
duplicate atom. It relies on Resolve to produce the single configuration box
from codec metadata.

### Forward format metadata through other callbacks

The plugin now reports the VP9 color model, chroma subsampling, and bit depth
in the codec registration data, the open buffer, and the first encoded packet
buffer. Logs confirms these calls return success. The MOV writer
still reports pixel format `-1`, and the output remains malformed. Therefore
these properties are not, by themselves, sufficient to populate the muxer's
codec-parameter pixel format.

## Current status

VP9 packets are produced and handed back to Resolve. The output contains one
`vpcC` atom, but it is still incomplete, so playback remains broken. Removing
the manual typed cookie eliminated the duplicate atom but did not solve the
original problem.

The diagnostic magic-number/version marker was temporary and has been removed
from the source. The useful diagnostic logs remain: codec registration
metadata and property statuses, open-buffer metadata statuses, encoder
pixel-format state after `avcodec_open2`, cookie behavior, encoded packet
details, and first-packet metadata statuses. These logs should be retained
until the muxer-side format path is understood.

## Work needed for a fix

The next step is to identify how Resolve maps codec metadata into the MOV
muxer's `AVCodecParameters.format`. Specifically:

* Compare the same registration/open properties and muxer logs for a built-in
  or known-working YUV420P video encoder. This can reveal which host-side
  metadata path is missing or different for the custom VP9 encoder.
* If the SDK does not expose the muxer track's pixel format, the correction
  likely needs to be made in Resolve's container integration, through a
  supported container-plugin API, or in a post-mux step that replaces the
  malformed atom. A plugin encoder's private `AVCodecContext` cannot directly
  mutate Resolve's separate muxer-side codec parameters.

Any workaround must produce exactly one valid `vpcC` atom in the VP9 sample
entry. The minimum byte-level acceptance condition is a `vpcC` atom with a
12-byte payload (20 bytes including its atom header), followed by successful
`ffprobe` stream and format inspection. The host log should also no longer
report `Unsupported pixel format (-1)` for this VP9 MOV track.

A post-export repair is plausible. The latest file appears to contain a VP9
video stream but a malformed vpcC box: it has only the four-byte FullBox
prefix, not the VP9 configuration fields a MOV reader expects. A script could
rebuild that box using the stream’s VP9 configuration.

The important caveat: don’t just overwrite bytes or change the box’s size. The
replacement changes nested MOV atom sizes and may require updating chunk
offsets, so the script should parse and rewrite the container structure—or
remux it with a tool that can read the repaired stream. The configuration
values also need to match the encoded VP9 stream; they can often be derived
from its headers or the encoder settings.

