#pragma once

#include <JuceHeader.h>
#include "PlayerAudio.h"
#include "PlayerGUI.h"
#include "MixerComponent.h"
#include "AudioVisualizer.h"

class MainComponent : public juce::AudioAppComponent,
                     public juce::Button::Listener
{
public:
    MainComponent();
    ~MainComponent() override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void paint(juce::Graphics& g) override;
    void resized() override;
    void buttonClicked(juce::Button* button) override;

private:
    PlayerAudio audioPlayer1;
    PlayerAudio audioPlayer2;
    
    // Tabbed Interface
    juce::TabbedComponent tabbedComponent;
    
    // Components for each tab
    std::unique_ptr<PlayerGUI> singlePlayer;
    std::unique_ptr<juce::Component> dualPlayerComponent;
    std::unique_ptr<MixerComponent> mixerComponent;
    std::unique_ptr<AudioVisualizer> visualizerComponent;
    
    // Mode switching buttons in header
    juce::TextButton singleModeButton;
    juce::TextButton dualModeButton;
    juce::TextButton mixerModeButton;
    
    juce::Label modeLabel;
    
    void createSinglePlayerTab();
    void createDualPlayerTab();
    void createMixerTab();
    void createVisualizerTab();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
