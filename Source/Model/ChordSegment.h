#pragma once

#include <JuceHeader.h>

struct ChordSegment {
  int startFrame = 0;
  int endFrame = 0;
  juce::String chordName;

  int length() const { return endFrame - startFrame + 1; }
  bool contains(int frame) const {
    return frame >= startFrame && frame <= endFrame;
  }
};
