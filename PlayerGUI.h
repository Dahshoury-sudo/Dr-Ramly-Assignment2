#pragma once

#include <JuceHeader.h>
#include "PlayerAudio.h"
#include "Wave.h"

class PlayerGUI : public juce::Component,
    public juce::Button::Listener,
    public juce::Slider::Listener,
    public juce::ComboBox::Listener,
    public juce::Timer
{
public:
    PlayerGUI(PlayerAudio& audio, int id = 1);

    void paint(juce::Graphics& g) override;
    void resized() override;
    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;
    void comboBoxChanged(juce::ComboBox* comboBoxThatHasChanged) override;
    void timerCallback() override;

    void updateMetadataDisplay();
    void rebuildPlaylistButtons();
    void loadTrackAtIndex(int index);
    
    // Session management
    void saveSession();
    void loadSession();

private:
    PlayerAudio& audioPlayer;
    int playerId;
    juce::Array<juce::File> playlistFiles;
    juce::OwnedArray<juce::TextButton> playlistButtons;

    // Control Buttons
    juce::ImageButton loadButton;
    juce::ImageButton playBtn;
    juce::ImageButton pauseBtn;
    juce::ImageButton stopBtn;
    juce::ImageButton restartBtn;
    juce::ImageButton startBtn;
    juce::ImageButton endBtn;
    juce::ImageButton mute;
    juce::ImageButton loop;
    juce::ImageButton forwardBtn;
    juce::ImageButton backwardBtn;

    // A-B Loop Controls
    juce::TextButton setAButton;
    juce::TextButton setBButton;
    juce::TextButton clearLoopButton;
    juce::ToggleButton segmentLoopToggle;
    
    // Marker Controls
    juce::TextButton addMarkerButton;
    juce::TextButton clearMarkersButton;
    juce::ComboBox markersComboBox;
    
    // Session Controls
    juce::TextButton saveSessionButton;
    juce::TextButton loadSessionButton;

    // Position Slider
    juce::Slider positionSlider;
    juce::Label positionLabel;

    // Image Assets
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

    // Auxiliary Components
    juce::Slider volumeSlider;
    juce::Slider speedSlider;
    Wave wave;

    // State and Volume
    bool isMuted = false;
    bool isLooping = false;
    float previousVolume = 0.5f;

    // UI labels
    juce::Label titleLabel;
    juce::Label artistLabel;
    juce::Label durationLabel;
    juce::Label playerIdLabel;

    // File Chooser
    std::unique_ptr<juce::FileChooser> fileChooser;

    // 🔹 Animated Background Variables
    float animationTime = 0.0f;
    juce::Random random;
    juce::Array<juce::Point<float>> particles;
    juce::Array<float> particleSizes;
    juce::Array<float> particleSpeeds;
    juce::Array<juce::Colour> particleColors; // Add this line

    // Helper functions
    void updatePositionDisplay();
    void updateMarkersComboBox();
    juce::String formatTime(double seconds);
    void initializeParticles();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};
