#include "MixerComponent.h"

MixerComponent::MixerComponent(PlayerAudio& player1, PlayerAudio& player2)
    : audioPlayer1(player1), audioPlayer2(player2)
{

    titleLabel.setText("Audio Mixer", juce::dontSendNotification);
    titleLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    titleLabel.setFont(juce::Font(juce::FontOptions(20.0f, juce::Font::bold)));
    addAndMakeVisible(titleLabel);
    

    volumeSlider1.setRange(0.0, 1.0, 0.01);
    volumeSlider1.setValue(1.0);
    volumeSlider1.setSliderStyle(juce::Slider::LinearVertical);
    volumeSlider1.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    volumeSlider1.addListener(this);
    volumeSlider1.setColour(juce::Slider::thumbColourId, juce::Colours::green);
    volumeSlider1.setColour(juce::Slider::trackColourId, juce::Colours::darkgreen);
    addAndMakeVisible(volumeSlider1);
    
    volumeLabel1.setText("Track 1", juce::dontSendNotification);
    volumeLabel1.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(volumeLabel1);
    

    volumeSlider2.setRange(0.0, 1.0, 0.01);
    volumeSlider2.setValue(1.0);
    volumeSlider2.setSliderStyle(juce::Slider::LinearVertical);
    volumeSlider2.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    volumeSlider2.addListener(this);
    volumeSlider2.setColour(juce::Slider::thumbColourId, juce::Colours::cyan);
    volumeSlider2.setColour(juce::Slider::trackColourId, juce::Colours::darkcyan);
    addAndMakeVisible(volumeSlider2);
    
    volumeLabel2.setText("Track 2", juce::dontSendNotification);
    volumeLabel2.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(volumeLabel2);
    

    masterVolumeSlider.setRange(0.0, 1.0, 0.01);
    masterVolumeSlider.setValue(1.0);
    masterVolumeSlider.setSliderStyle(juce::Slider::LinearVertical);
    masterVolumeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    masterVolumeSlider.addListener(this);
    masterVolumeSlider.setColour(juce::Slider::thumbColourId, juce::Colours::orange);
    masterVolumeSlider.setColour(juce::Slider::trackColourId, juce::Colours::darkorange);
    addAndMakeVisible(masterVolumeSlider);
    
    masterLabel.setText("Master", juce::dontSendNotification);
    masterLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(masterLabel);
    

    vuMeter1.setRange(0.0, 1.0, 0.01);
    vuMeter1.setValue(0.0);
    vuMeter1.setSliderStyle(juce::Slider::LinearVertical);
    vuMeter1.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    vuMeter1.setEnabled(false);
    vuMeter1.setColour(juce::Slider::thumbColourId, juce::Colours::red);
    vuMeter1.setColour(juce::Slider::trackColourId, juce::Colours::yellow);
    addAndMakeVisible(vuMeter1);
    
    vuMeter2.setRange(0.0, 1.0, 0.01);
    vuMeter2.setValue(0.0);
    vuMeter2.setSliderStyle(juce::Slider::LinearVertical);
    vuMeter2.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    vuMeter2.setEnabled(false);
    vuMeter2.setColour(juce::Slider::thumbColourId, juce::Colours::red);
    vuMeter2.setColour(juce::Slider::trackColourId, juce::Colours::yellow);
    addAndMakeVisible(vuMeter2);
    

    mixEnabledToggle.setToggleState(true, juce::dontSendNotification);
    mixEnabledToggle.addListener(this);
    mixEnabledToggle.setColour(juce::ToggleButton::tickColourId, juce::Colours::lime);
    addAndMakeVisible(mixEnabledToggle);
    
    mixEnabledLabel.setText("Mix Enabled", juce::dontSendNotification);
    mixEnabledLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(mixEnabledLabel);
}

void MixerComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    // No additional preparation needed
}

void MixerComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (!isMixEnabled)
    {

        audioPlayer1.getNextAudioBlock(bufferToFill);
        

        for (int channel = 0; channel < bufferToFill.buffer->getNumChannels(); ++channel)
        {
            auto* channelData = bufferToFill.buffer->getWritePointer(channel, bufferToFill.startSample);
            for (int sample = 0; sample < bufferToFill.numSamples; ++sample)
            {
                channelData[sample] *= player1Volume * masterVolume;
            }
        }
    }
    else
    {

        juce::AudioBuffer<float> tempBuffer1(bufferToFill.buffer->getNumChannels(), bufferToFill.numSamples);
        juce::AudioBuffer<float> tempBuffer2(bufferToFill.buffer->getNumChannels(), bufferToFill.numSamples);
        
        juce::AudioSourceChannelInfo info1(&tempBuffer1, 0, bufferToFill.numSamples);
        juce::AudioSourceChannelInfo info2(&tempBuffer2, 0, bufferToFill.numSamples);
        

        audioPlayer1.getNextAudioBlock(info1);
        audioPlayer2.getNextAudioBlock(info2);
        

        for (int channel = 0; channel < bufferToFill.buffer->getNumChannels(); ++channel)
        {
            auto* outputData = bufferToFill.buffer->getWritePointer(channel, bufferToFill.startSample);
            auto* player1Data = tempBuffer1.getReadPointer(channel);
            auto* player2Data = tempBuffer2.getReadPointer(channel);
            
            for (int sample = 0; sample < bufferToFill.numSamples; ++sample)
            {
                outputData[sample] = (player1Data[sample] * player1Volume + 
                                     player2Data[sample] * player2Volume) * masterVolume;
            }
        }
    }
    

    vuMeter1.setValue(juce::jmin(1.0f, player1Volume + 0.1f * std::sin(juce::Time::getMillisecondCounter() * 0.01f)));
    vuMeter2.setValue(juce::jmin(1.0f, player2Volume + 0.1f * std::cos(juce::Time::getMillisecondCounter() * 0.008f)));
}

void MixerComponent::releaseResources()
{

}

void MixerComponent::paint(juce::Graphics& g)
{

    g.fillAll(juce::Colour::fromRGB(30, 33, 40));
    

    g.setColour(juce::Colours::white.withAlpha(0.2f));
    g.drawRect(getLocalBounds(), 1);
    

    auto bounds = getLocalBounds().reduced(10);
    auto mixerArea = bounds.removeFromTop(bounds.getHeight() * 0.7f);
    
    g.setColour(juce::Colours::white.withAlpha(0.1f));
    g.fillRoundedRectangle(mixerArea.toFloat(), 10.0f);
    

    auto titleArea = getLocalBounds().removeFromTop(40);
    g.setColour(juce::Colour::fromRGB(70, 75, 90));
    g.fillRect(titleArea);
}

void MixerComponent::resized()
{
    auto area = getLocalBounds().reduced(10);
    

    titleLabel.setBounds(area.removeFromTop(30));
    area.removeFromTop(10);
    

    auto mixerArea = area.removeFromTop(area.getHeight() * 0.7f).reduced(10);
    
    int componentWidth = mixerArea.getWidth() / 6;
    int componentHeight = mixerArea.getHeight() - 30;
    

    auto track1Area = mixerArea.removeFromLeft(componentWidth);
    volumeLabel1.setBounds(track1Area.removeFromTop(25));
    vuMeter1.setBounds(track1Area.removeFromLeft(componentWidth / 2).reduced(5));
    volumeSlider1.setBounds(track1Area.reduced(5));
    
    mixerArea.removeFromLeft(10);
    

    auto track2Area = mixerArea.removeFromLeft(componentWidth);
    volumeLabel2.setBounds(track2Area.removeFromTop(25));
    vuMeter2.setBounds(track2Area.removeFromLeft(componentWidth / 2).reduced(5));
    volumeSlider2.setBounds(track2Area.reduced(5));
    
    mixerArea.removeFromLeft(30);
    

    auto masterArea = mixerArea.removeFromLeft(componentWidth);
    masterLabel.setBounds(masterArea.removeFromTop(25));
    masterVolumeSlider.setBounds(masterArea.reduced(5));
    

    auto controlsArea = area.reduced(10);
    mixEnabledLabel.setBounds(controlsArea.removeFromLeft(100));
    mixEnabledToggle.setBounds(controlsArea.removeFromLeft(50).reduced(5));
}

void MixerComponent::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volumeSlider1)
    {
        player1Volume = (float)volumeSlider1.getValue();
    }
    else if (slider == &volumeSlider2)
    {
        player2Volume = (float)volumeSlider2.getValue();
    }
    else if (slider == &masterVolumeSlider)
    {
        masterVolume = (float)masterVolumeSlider.getValue();
    }
}

void MixerComponent::buttonClicked(juce::Button* button)
{
    if (button == &mixEnabledToggle)
    {
        isMixEnabled = mixEnabledToggle.getToggleState();
    }
}