#pragma once

#include <JuceHeader.h>
#include "PlayerAudio.h"

class MixerComponent : public juce::Component,
                      public juce::Slider::Listener,
                      public juce::Button::Listener
{
public:
    MixerComponent(PlayerAudio& player1, PlayerAudio& player2);
    
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate);
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill);
    void releaseResources();
    
    void paint(juce::Graphics& g) override;
    void resized() override;
    void sliderValueChanged(juce::Slider* slider) override;
    void buttonClicked(juce::Button* button) override;

private:
    PlayerAudio& audioPlayer1;
    PlayerAudio& audioPlayer2;
    
    // Vertical sliders for professional look
    juce::Slider volumeSlider1;
    juce::Slider volumeSlider2;
    juce::Slider masterVolumeSlider;
    juce::ToggleButton mixEnabledToggle;
    
    juce::Label volumeLabel1;
    juce::Label volumeLabel2;
    juce::Label masterLabel;
    juce::Label mixEnabledLabel;
    juce::Label titleLabel;
    
    // VU Meters
    juce::Slider vuMeter1;
    juce::Slider vuMeter2;
    
    float player1Volume = 1.0f;
    float player2Volume = 1.0f;
    float masterVolume = 1.0f;
    bool isMixEnabled = true;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MixerComponent)
};