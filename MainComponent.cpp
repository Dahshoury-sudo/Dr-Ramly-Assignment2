#include "MainComponent.h"

MainComponent::MainComponent()
    : tabbedComponent(juce::TabbedButtonBar::TabsAtTop),
      singleModeButton("Single Player"),
      dualModeButton("Dual Players"), 
      mixerModeButton("Audio Mixer"),
      modeLabel("modeLabel", "Audio Player Modes")
{
    // Setup mode switching buttons
    singleModeButton.addListener(this);
    dualModeButton.addListener(this);
    mixerModeButton.addListener(this);
    
    singleModeButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkblue);
    dualModeButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkred);
    mixerModeButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkgreen);
    
    addAndMakeVisible(singleModeButton);
    addAndMakeVisible(dualModeButton);
    addAndMakeVisible(mixerModeButton);
    
    modeLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    modeLabel.setFont(juce::Font(juce::FontOptions(16.0f, juce::Font::bold)));
    addAndMakeVisible(modeLabel);
    
    // Create tabs
    createSinglePlayerTab();
    createDualPlayerTab();
    createMixerTab();
    createVisualizerTab();
    
    addAndMakeVisible(tabbedComponent);
    
    setSize(1000, 700);
    setAudioChannels(0, 2);
}

MainComponent::~MainComponent()
{
    shutdownAudio();
}

void MainComponent::createSinglePlayerTab()
{
    singlePlayer = std::make_unique<PlayerGUI>(audioPlayer1, 1);
    tabbedComponent.addTab("Single Player", juce::Colours::darkgrey, singlePlayer.get(), false);
}

void MainComponent::createDualPlayerTab()
{
    // Create a simple component for dual players
    dualPlayerComponent = std::make_unique<juce::Component>();
    
    // Create both players
    auto* player1 = new PlayerGUI(audioPlayer1, 1);
    auto* player2 = new PlayerGUI(audioPlayer2, 2);
    
    // Add them to the component
    dualPlayerComponent->addAndMakeVisible(player1);
    dualPlayerComponent->addAndMakeVisible(player2);
    
    // Set the size
    dualPlayerComponent->setSize(1000, 600);
    
    // Layout the players side by side
    auto area = dualPlayerComponent->getLocalBounds().reduced(10);
    int playerWidth = area.getWidth() / 2 - 5;
    
    player1->setBounds(area.removeFromLeft(playerWidth));
    area.removeFromLeft(10); // Spacing between players
    player2->setBounds(area);
    
    // Add to tabbed component
    tabbedComponent.addTab("Dual Players", juce::Colours::darkgrey, dualPlayerComponent.get(), false);
}

void MainComponent::createMixerTab()
{
    mixerComponent = std::make_unique<MixerComponent>(audioPlayer1, audioPlayer2);
    tabbedComponent.addTab("Audio Mixer", juce::Colours::darkgrey, mixerComponent.get(), false);
}

void MainComponent::createVisualizerTab()
{
    visualizerComponent = std::make_unique<AudioVisualizer>(audioPlayer1, audioPlayer2);
    tabbedComponent.addTab("Visualizer", juce::Colours::darkgrey, visualizerComponent.get(), false);
}

void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    audioPlayer1.prepareToPlay(samplesPerBlockExpected, sampleRate);
    audioPlayer2.prepareToPlay(samplesPerBlockExpected, sampleRate);
    
    if (mixerComponent)
        mixerComponent->prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    // Always use mixer for audio output
    if (mixerComponent)
        mixerComponent->getNextAudioBlock(bufferToFill);
    else
        bufferToFill.clearActiveBufferRegion();
}

void MainComponent::releaseResources()
{
    audioPlayer1.releaseResources();
    audioPlayer2.releaseResources();
    
    if (mixerComponent)
        mixerComponent->releaseResources();
}

void MainComponent::paint(juce::Graphics& g)
{
    // Professional gradient background
    juce::ColourGradient gradient(
        juce::Colour::fromRGB(40, 44, 52), 0, 0,
        juce::Colour::fromRGB(25, 28, 33), 0, (float)getHeight(),
        false
    );
    g.setGradientFill(gradient);
    g.fillAll();
    
    // Draw header
    auto header = getLocalBounds().removeFromTop(80);
    g.setColour(juce::Colours::white.withAlpha(0.1f));
    g.fillRect(header);
    
    // Draw title
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(juce::FontOptions(24.0f, juce::Font::bold)));
    g.drawText("Professional Audio Player", header.removeFromTop(40), juce::Justification::centred);
}

void MainComponent::resized()
{
    auto area = getLocalBounds();
    
    // Header area with mode buttons
    auto headerArea = area.removeFromTop(80).reduced(10);
    modeLabel.setBounds(headerArea.removeFromLeft(150));
    headerArea.removeFromLeft(20);
    
    int buttonWidth = 120;
    singleModeButton.setBounds(headerArea.removeFromLeft(buttonWidth).reduced(2));
    headerArea.removeFromLeft(10);
    dualModeButton.setBounds(headerArea.removeFromLeft(buttonWidth).reduced(2));
    headerArea.removeFromLeft(10);
    mixerModeButton.setBounds(headerArea.removeFromLeft(buttonWidth).reduced(2));
    
    // Tabbed component takes rest of space
    tabbedComponent.setBounds(area);
}

void MainComponent::buttonClicked(juce::Button* button)
{
    if (button == &singleModeButton)
    {
        tabbedComponent.setCurrentTabIndex(0);
    }
    else if (button == &dualModeButton)
    {
        tabbedComponent.setCurrentTabIndex(1);
    }
    else if (button == &mixerModeButton)
    {
        tabbedComponent.setCurrentTabIndex(2);
    }
}
