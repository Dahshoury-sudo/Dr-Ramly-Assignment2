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

    // 🔹 New function to update metadata display
    void updateMetadataDisplay();

private:
    PlayerAudio& audioPlayer;
    juce::Array<juce::File> playlistFiles;               // store all loaded audio files
    juce::OwnedArray<juce::TextButton> playlistButtons;  // one button per track

    void rebuildPlaylistButtons();                       // helper to rebuild playlist
    void loadTrackAtIndex(int index);                    // play a track by index

    juce::TextButton loadButton{ "Load Files" };
    juce::TextButton restartButton{ "Restart" };
    juce::TextButton stopButton{ "Pause" };
    juce::TextButton playButton{ "Play" };
    juce::TextButton endButton{ "Go to end" };
    juce::Slider volumeSlider;

    // 🔹 New UI labels
    juce::Label titleLabel;
    juce::Label artistLabel;
    juce::Label durationLabel;

    std::unique_ptr<juce::FileChooser> fileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};
