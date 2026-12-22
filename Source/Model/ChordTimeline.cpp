#include "ChordTimeline.h"
#include "ChordSegment.h"
#include "juce_core/juce_core.h"
#include <vector>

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

void ChordTimeline::rename(int index, const juce::String &newName) {
  segments[index].chordName = newName;
}

bool ChordTimeline::remove(int index) {
  if (index < 0 || index >= static_cast<int>(segments.size())) {
    return false;
  }
  segments.erase(segments.begin() + index);

  edited = true;
  notifyListeners();
  return true;
}

bool ChordTimeline::insertRange(int newStart, int newEnd,
                                const juce::String &name) {
  newStart = juce::jmax(0, newStart);
  newEnd = juce::jmin(numFrames - 1, newEnd);
  if (newEnd < newStart) {
    return false;
  }

  const ChordSegment newSeg{newStart, newEnd, name};
  std::vector<ChordSegment> result;
  result.reserve(segments.size() + 2);
  bool inserted = false;

  for (const auto &s : segments) {
    // everything left of the new segment stays the same
    if (s.endFrame < newStart) {
      result.push_back(s);
      continue;
    }

    // insert new seg and then keep everything to the right
    if (s.startFrame > newEnd) {
      if (!inserted) {
        result.push_back(newSeg);
        inserted = true;
      }

      result.push_back(s);
      continue;
    }

    // overlaps: keep left rest, new segment, keep right rest
    if (s.startFrame < newStart) {
      result.push_back({s.startFrame, newStart - 1, s.chordName});
    }

    if (!inserted) {
      result.push_back(newSeg);
      inserted = true;
    }

    if (s.endFrame > newEnd) {
      result.push_back({newEnd + 1, s.endFrame, s.chordName});
    }
  }

  // if still not inserted newSeg goes to the end
  if (!inserted) {
    result.push_back(newSeg);
  }

  segments = std::move(result);
  // TODO: mergeAdjecentDuplicates();

  edited = true;
  notifyListeners();
  return true;
}

bool ChordTimeline::insertAt(int centerFrame, const juce::String &name) {
  const int d = getDefaultFrames();
  const int start = centerFrame - d / 2;
  return insertRange(start, start + d - 1, name);
}

int ChordTimeline::getMinFrames() const {
  return juce::jmax(1, juce::roundToInt(minSegmentSeconds * framesPerSecond));
}

int ChordTimeline::getDefaultFrames() const {
  return juce::jmax(getMinFrames(),
                    juce::roundToInt(defaultInsertSeconds * framesPerSecond));
}
