#pragma once

#include <JuceHeader.h>
#include "PlayerAudio.h"

class PlayerGUI : public juce::Component,
    public juce::Button::Listener,
    public juce::Slider::Listener
{
public:
    PlayerGUI(PlayerAudio& audio);
    ~PlayerGUI() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;

    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;

    float getVolume() const { return (float)volumeSlider.getValue(); }
    void setVolume(float newVolume)
    {
        volumeSlider.setValue(newVolume);
        audioPlayer.setGain(newVolume);
    }

private:
    PlayerAudio& audioPlayer;

    juce::TextButton loadButton{ "Load" };
    juce::TextButton playBtn{ "Play" };
    juce::TextButton pauseBtn{ "Pause" };
    juce::TextButton stopBtn{ "Stop" };
    juce::TextButton restartBtn{ "Restart" };
    juce::TextButton startBtn{ "To Start" };
    juce::TextButton endBtn{ "To End" };
    juce::TextButton mute{ "Mute" };
    juce::TextButton loop{ "Loop" };

    juce::Slider volumeSlider;
    juce::Slider speedSlider; // سلايدر التحكم في السرعة

    bool isMuted = false;
    bool isLooping = false;
    float previousVolume = 0.5f;

    std::unique_ptr<juce::FileChooser> fileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};