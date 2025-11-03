#pragma once

#include <JuceHeader.h>
#include "PlayerAudio.h"
#include "Wave.h"

class PlayerGUI : public juce::Component,
    public juce::Button::Listener,
    public juce::Slider::Listener
{
public:
    // ✅ Constructor
    PlayerGUI(PlayerAudio& audio);

    // ✅ Override JUCE functions
    void paint(juce::Graphics& g) override;
    void resized() override;
    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;

    // 🔹 New function to update metadata display
    void updateMetadataDisplay();

    // 🔹 Helper functions that need to be public/callable if used outside
    void rebuildPlaylistButtons();
    void loadTrackAtIndex(int index);


private:
    // --- Application References and Data ---
    PlayerAudio& audioPlayer;
    juce::Array<juce::File> playlistFiles;          // Store all loaded audio files
    juce::OwnedArray<juce::TextButton> playlistButtons; // One button per track

    // --- Control Buttons (ImageButtons used for main control) ---
    // NOTE: If you use ImageButtons for these, you cannot use TextButtons with the same name.
    juce::ImageButton loadButton;
    juce::ImageButton playBtn;
    juce::ImageButton pauseBtn;
    juce::ImageButton stopBtn;
    juce::ImageButton restartBtn;
    juce::ImageButton startBtn;
    juce::ImageButton endBtn;
    juce::ImageButton mute;
    juce::ImageButton loop;
    juce::ImageButton forwardBtn;   // ⏩
    juce::ImageButton backwardBtn;  // ⏪

    // --- Image Assets (Used in the constructor initialization) ---
    juce::Image imgLoad;
    juce::Image imgPlay;
    juce::Image imgPause;
    juce::Image imgStop;
    juce::Image imgRestart;
    juce::Image imgStart;
    juce::Image imgEnd;
    juce::Image imgMute;
    juce::Image imgLoop;
    juce::Image imgforward;
    juce::Image imgbackward;

    // --- Auxiliary Components ---
    juce::Slider volumeSlider;
    juce::Slider speedSlider;
    Wave wave;

    // --- State and Volume ---
    bool isMuted = false;
    bool isLooping = false;
    float previousVolume = 0.5f;

    // 🔹 New UI labels
    juce::Label titleLabel;
    juce::Label artistLabel;
    juce::Label durationLabel;

    // ✅ File Chooser
    std::unique_ptr<juce::FileChooser> fileChooser;

    // --- Text Buttons for control ---
    juce::TextButton stopButton;
    juce::TextButton playButton;
    juce::TextButton endButton;
    juce::TextButton restartButton;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};