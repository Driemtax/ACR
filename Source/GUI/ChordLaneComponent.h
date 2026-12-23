#pragma once

#include "../Audio/AudioEngine.h"
#include "../Model/ChordTimeline.h"
#include "juce_core/system/juce_PlatformDefs.h"
#include "juce_gui_basics/juce_gui_basics.h"
#include <JuceHeader.h>

class ChordLaneComponent : public juce::Component,
                           public ChordTimeline::Listener {
public:
  ChordLaneComponent(ChordTimeline &timeline, AudioEngine &engine,
                     int pixelsPerFrame);
  ~ChordLaneComponent() override;

  // Component
  void paint(juce::Graphics &g) override;
  // void mouseMove(const juce::MouseEvent &e) override;
  // void mouseExit(const juce::MouseEvent &e) override;
  // void mouseDown(const juce::MouseEvent &e) override;
  // void mouseDrag(const juce::MouseEvent &e) override;
  // void mouseUp(const juce::MouseEvent &e) override;
  // bool keyPressed(const juce::KeyPress &key) override;

  // ChordTimeline::Listener
  void chordTimelineChanged(const ChordTimeline &) override;

private:
  struct HitResult {
    enum class Type { None, Segment, Gap, Edge } type = Type::None;
    int index = -1; // Segment index or index of the segment right of the gap
    int boundaryFrame = -1; // if edge: min or maxFrame
    bool sharedBoundary = false;
  };

  struct DragState {
    bool active = false;
    int edgeIndex = -1;
    bool altMode = false;
    int originalFrame = -1;
    int previewFrame = -1;
  };

  HitResult hitTestX(float x) const;
  float frameToX(int frame) const { return (float)(frame * pixelsPerFrame); }

  ChordTimeline &timeline;
  AudioEngine &audioEngine;
  int pixelsPerFrame;
  float edgeTolerancePx = 4.0f;

  HitResult hover;
  DragState drag;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChordLaneComponent)
};
