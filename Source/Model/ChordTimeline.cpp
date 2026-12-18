#include "ChordTimeline.h"

void ChordTimeline::notifyListeners() {
  listeners.call([this](Listener &l) { l.chordTimelineChanged(*this); });
}

void ChordTimeline::setFromAnalysis(
    const std::vector<ChordSegment> &analysisSegments, int totalFrames,
    double sampleRate, int hopSize) {
  segments.clear();
  for (const auto &seg : analysisSegments) {
    if (seg.chordName.isNotEmpty()) {
      segments.push_back(seg);
    }
  }
  numFrames = totalFrames;
  framesPerSecond = hopSize > 0 ? sampleRate / hopSize : 0.0;
  edited = false;
  notifyListeners();
}

void ChordTimeline::clear() {
  segments.clear();
  numFrames = 0;
  framesPerSecond = 0.0;
  edited = false;
  notifyListeners();
}
