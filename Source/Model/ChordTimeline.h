#pragma once

#include "ChordSegment.h"
#include "juce_core/juce_core.h"
#include "juce_core/system/juce_PlatformDefs.h"
#include <JuceHeader.h>
#include <vector>

class ChordTimeline {
public:
  class Listener {
  public:
    virtual ~Listener() = default;
    virtual void chordTimelineChanged(const ChordTimeline &timeline) = 0;
  };

  ChordTimeline() = default;

  void addListener(Listener *l) { listeners.add(l); }
  void removeListener(Listener *l) { listeners.remove(l); }

  const std::vector<ChordSegment> &getSegments() const { return segments; }
  int getNumFrames() const { return numFrames; }
  bool isEdited() const { return edited; }
  double getFramesPerSecond() const { return framesPerSecond; }

  void setFromAnalysis(const std::vector<ChordSegment> &analysisSegments,
                       int totalFrames, double sampleRate, int hopSize);
  void clear();

  // --- Operations ---

private:
  void notifyListeners();

  std::vector<ChordSegment> segments;
  int numFrames = 0;
  double framesPerSecond = 0.0f;
  bool edited = false;
  juce::ListenerList<Listener> listeners;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChordTimeline)
};
