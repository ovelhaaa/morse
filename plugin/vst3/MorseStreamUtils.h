#ifndef MORSE_VST3_STREAM_UTILS_H
#define MORSE_VST3_STREAM_UTILS_H

#ifdef MORSE_HAS_VST3_SDK

#include "pluginterfaces/base/ibstream.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace morse_vst3 {

/**
 * Robust, host-tolerant IBStream reader shared by MorseProcessor::setState()
 * and MorseController::setComponentState() (M2.5).
 *
 * Handles:
 *  - Partial reads smaller than the chunk buffer (streaming hosts)
 *  - Final trailing chunk smaller than 1024 bytes
 *  - Hosts returning kResultFalse or kResultOk with numRead == 0 at EOF
 *  - Strict 1 MiB payload ceiling to guard against corrupted or hostile streams
 */
inline bool readAllFromIBStream(
    Steinberg::IBStream* stream,
    std::vector<uint8_t>& outBytes,
    size_t maxBytes = 1024u * 1024u) {
  outBytes.clear();
  if (!stream) return false;

  uint8_t chunk[1024];
  while (true) {
    Steinberg::int32 numRead = 0;
    const Steinberg::tresult res =
        stream->read(chunk, static_cast<Steinberg::int32>(sizeof(chunk)), &numRead);

    if (numRead < 0) {
      outBytes.clear();
      return false;
    }
    if (numRead > 0) {
      if (outBytes.size() + static_cast<size_t>(numRead) > maxBytes) {
        outBytes.clear();
        return false;
      }
      outBytes.insert(outBytes.end(), chunk, chunk + numRead);
    }

    // Standard EOF: numRead == 0, or non-Ok return after consuming available bytes
    if (numRead == 0) {
      return (res == Steinberg::kResultOk || res == Steinberg::kResultFalse);
    }
    if (res != Steinberg::kResultOk) {
      // Some hosts return kResultFalse on the final partial read
      return (res == Steinberg::kResultFalse);
    }
  }
}

/**
 * Robust, host-tolerant IBStream writer handling partial writes cleanly.
 */
inline bool writeAllToIBStream(
    Steinberg::IBStream* stream,
    const uint8_t* data,
    size_t size) {
  if (!stream || (!data && size > 0)) return false;

  size_t offset = 0;
  while (offset < size) {
    const size_t remaining = size - offset;
    const Steinberg::int32 toWrite =
        remaining > 0x3FFFFFFFu ? 0x3FFFFFFF : static_cast<Steinberg::int32>(remaining);
    Steinberg::int32 written = 0;
    const Steinberg::tresult res =
        stream->write(const_cast<uint8_t*>(data + offset), toWrite, &written);
    if (res != Steinberg::kResultOk || written <= 0) {
      return false;
    }
    offset += static_cast<size_t>(written);
  }
  return true;
}

} // namespace morse_vst3

#endif /* MORSE_HAS_VST3_SDK */

#endif /* MORSE_VST3_STREAM_UTILS_H */
