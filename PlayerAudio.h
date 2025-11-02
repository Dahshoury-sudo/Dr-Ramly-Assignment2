#pragma once
#include <JuceHeader.h>

class PlayerAudio : public juce::AudioSource
{
public:
    PlayerAudio();
    ~PlayerAudio() override;
    juce::File currentFile;
    const juce::File& getCurrentFile() const { return currentFile; }
    juce::String getMetadataValue(const juce::String& key) const;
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

    // 🔹 New additions
    const juce::StringPairArray& getMetadata() const { return metadata; }

private:
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;



    // 🔹 Metadata storage
    juce::StringPairArray metadata;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerAudio)
};
