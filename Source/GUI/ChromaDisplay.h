#pragma once

#include "../Audio/AudioEngine.h"
#include "../Model/ChordSegment.h"
#include "../Model/ChordTimeline.h"
#include "juce_audio_basics/juce_audio_basics.h"
#include "juce_core/system/juce_PlatformDefs.h"
#include "juce_gui_basics/juce_gui_basics.h"
#include <JuceHeader.h>
#include <memory>
#include <vector>

class ChromaWindow;

class ChromaDisplay : public juce::Component, public ChordTimeline::Listener {
public:
  ChromaDisplay(AudioEngine &engine, ChordTimeline &tl);
  ~ChromaDisplay() override;

  void chordTimelineChanged(const ChordTimeline &) override;
  void setChromaData(const juce::AudioBuffer<float> &chroma,
                     const double framesPerSecond);
  void mouseDown(const juce::MouseEvent &e) override;
  void paint(juce::Graphics &g) override;

  void closeChromaWindow();

private:
  AudioEngine &audioEngine;
  juce::Image chromaImage;
  ChordTimeline &timeline;
  int pixelsPerFrame = 1;

  std::unique_ptr<ChromaWindow> chromaWindow;

  double framesPerSecond = 0.0;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChromaDisplay);
};
