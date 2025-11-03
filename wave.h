#pragma once

#include <JuceHeader.h>
#include "PlayerAudio.h"

class Wave : public juce::Component,
    public juce::ChangeListener,
    public juce::Timer
{
public:
    Wave(PlayerAudio& audio);
    ~Wave() override;

    void paint(juce::Graphics& g) override;
    void mouseDown(const juce::MouseEvent& event) override;
    void mouseDrag(const juce::MouseEvent& event) override;

    void changeListenerCallback(juce::ChangeBroadcaster* source) override;
    void timerCallback() override;

private:
    void drawPlayhead(juce::Graphics& g);
    void drawLoopSegment(juce::Graphics& g);
    void drawMarkers(juce::Graphics& g);
    double getTimeForXPosition(int x) const;

    PlayerAudio& audioPlayer;
    juce::AudioThumbnail& thumbnail;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Wave)
};

