#pragma once

#include "../Audio/AudioEngine.h"
#include "../Model/ChordTimeline.h"
#include "ChordInfoPanel.h"
#include "GuitarView.h"
#include "ScaleSelector.h"
#include "juce_core/system/juce_PlatformDefs.h"
#include "juce_events/juce_events.h"
#include "juce_graphics/juce_graphics.h"
#include "juce_gui_basics/juce_gui_basics.h"
#include <JuceHeader.h>
#include <vector>

class InstrumentComponent : public juce::Component,
                            public juce::Timer,
                            public ChordTimeline::Listener {
public:
  InstrumentComponent(AudioEngine &engine, ChordTimeline &timeline);
  ~InstrumentComponent() override;

  GuitarView &getGuitarView() { return guitarView; }
  ChordInfoPanel &getChordInfoPanel() { return chordInfoPanel; }

  void chordTimelineChanged(const ChordTimeline &) override;

  void paint(juce::Graphics &g) override;
  void resized() override;
  void timerCallback() override;

private:
  AudioEngine &audioEngine;
  GuitarView guitarView;
  ChordInfoPanel chordInfoPanel;
  ChordTimeline &timeline;

  std::vector<GuitarView::FretLabel> activeScaleLabels;

  int currentSegmentIndex = -1;
  void updateUIForSegment(int segmentIndex);

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(InstrumentComponent)
};
