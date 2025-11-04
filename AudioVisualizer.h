#pragma once

#include <JuceHeader.h>
#include "PlayerAudio.h"

class AudioVisualizer : public juce::Component,
                       public juce::Timer,
                       public juce::Button::Listener
{
public:
    AudioVisualizer(PlayerAudio& player1, PlayerAudio& player2);
    ~AudioVisualizer() override;
    
    void paint(juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;
    void buttonClicked(juce::Button* button) override;
    
    void setVisualizerType(int type) { visualizerType = type; repaint(); }

private:
    PlayerAudio& audioPlayer1;
    PlayerAudio& audioPlayer2;
    
    juce::Array<float> audioData1;
    juce::Array<float> audioData2;
    juce::Array<float> spectrumData1;
    juce::Array<float> spectrumData2;
    
    int visualizerType = 0; // 0=Waveform, 1=Spectrum, 2=Circular
    
    juce::Label titleLabel;
    juce::TextButton waveformButton;
    juce::TextButton spectrumButton;
    juce::TextButton circularButton;
    
    void updateAudioData();
    void drawWaveform(juce::Graphics& g);
    void drawSpectrum(juce::Graphics& g);
    void drawCircularVisualizer(juce::Graphics& g);
    void drawOscilloscope(juce::Graphics& g);
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AudioVisualizer)
};