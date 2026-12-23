#include "ChordLaneComponent.h"
#include "juce_graphics/juce_graphics.h"

ChordLaneComponent::ChordLaneComponent(ChordTimeline &tl, AudioEngine &engine,
                                       int ppf)
    : timeline(tl), audioEngine(engine), pixelsPerFrame(ppf) {
  timeline.addListener(this);
}

ChordLaneComponent::~ChordLaneComponent() { timeline.removeListener(this); }

void ChordLaneComponent::chordTimelineChanged(const ChordTimeline &) {
  repaint();
}

void ChordLaneComponent::paint(juce::Graphics &g) {
  const auto clip = g.getClipBounds();
  const int textPadding = 5;

  g.setFont(14.0f);

  for (const auto &seg : timeline.getSegments()) {
    const int x = static_cast<int>(frameToX(seg.startFrame));
    const int width = seg.length() * pixelsPerFrame;

    // draw vertical line to seperate segments
    g.setColour(juce::Colours::white.withAlpha(0.8f));
    g.drawLine(static_cast<float>(x), 0, static_cast<float>(x),
               static_cast<float>(clip.getBottom()), 1.0f);

    g.setColour(juce::Colours::orange);

    // only draw what is visible
    if (x + width < clip.getX()) {
      continue;
    }

    if (x > clip.getRight()) {
      break;
    }

    if (seg.chordName.isEmpty() || seg.chordName == "N") {
      continue;
    }

    g.drawText(seg.chordName, x + textPadding, 0, width - textPadding,
               getHeight(), juce::Justification::centredLeft, true);
  }
}
