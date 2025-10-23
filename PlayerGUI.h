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

    juce::TextButton loadButton{ "load" };
    juce::TextButton playBtn{ juce::CharPointer_UTF8("PLay") }; // 
    juce::TextButton stopBtn{ juce::CharPointer_UTF8("stop") }; // ⏹
    juce::TextButton restartBtn{ "Restart" };
    juce::TextButton pauseBtn{ juce::CharPointer_UTF8("Pause") };
    juce::TextButton mute{ "Mute" };
    bool isMuted = false;
    float previousVolume = 0.5f;
    juce::TextButton loop{ "Loop" };
    bool isLooping = false;

    juce::TextButton startBtn{ ("to start") }; // |◄
    juce::TextButton endBtn{ ("to end") };   // ►|
    juce::Slider volumeSlider;

    std::unique_ptr<juce::FileChooser> fileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};