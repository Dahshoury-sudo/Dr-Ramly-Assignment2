#pragma once

#include <JuceHeader.h>

class PlayerAudio : public juce::AudioSource
{
public:
    PlayerAudio();
    ~PlayerAudio() override;

    void setPlaybackSpeed(double newSpeed);
    double getPlaybackSpeed() const { return playbackSpeed; }

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void loadFile(const juce::File& file);
    void start();
    void stop();
    void setPosition(double position);
    void setGain(float gain);

    bool isPlaying() const { return transportSource.isPlaying(); }
    double getLengthInSeconds() const;
    double getCurrentPosition() const { return transportSource.getCurrentPosition(); }
    void setLooping(bool shouldLoop);

private:
    bool isLooping = false;

    double playbackSpeed = 1.0; // تحكم في السرعة

    juce::ResamplingAudioSource resampleSource{ &transportSource, false, 2 }; // للتحكم في السرعة

    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerAudio)
};
