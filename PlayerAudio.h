#pragma once

#include <JuceHeader.h>

class PlayerAudio : public juce::AudioSource
{
public:
    PlayerAudio();
    ~PlayerAudio() override;

    // --- Control and State ---
    void setPlaybackSpeed(double newSpeed);
    double getPlaybackSpeed() const { return playbackSpeed; }

    void start();
    void stop();
    void setPosition(double position);
    void setGain(float gain);

    // JUCE AudioSource overrides
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    // --- Playback Info ---
    bool isPlaying() const { return transportSource.isPlaying(); }
    double getCurrentPosition() const { return transportSource.getCurrentPosition(); }
    double getLengthInSeconds() const; // Assumes implementation in .cpp

    // --- File and Metadata ---
    void loadFile(const juce::File& file);

    const juce::File& getCurrentFile() const { return currentFile; }
    void setLooping(bool shouldLoop); // Moved next to file/state management

    // Metadata Getters (Returns the stored metadata array)
    const juce::StringPairArray& getMetadata() const { return metadata; }

    // Convenience getter for a single metadata value
    juce::String getMetadataValue(const juce::String& key) const;

    // --- Visuals ---
    juce::AudioThumbnail& getAudioThumbnail() { return thumbnail; }


private:
    // --- Data Members ---

    // File
    juce::File currentFile;
    juce::AudioFormatManager formatManager;

    // Transport and Source Chain
    juce::AudioTransportSource transportSource;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::ResamplingAudioSource resampleSource{ &transportSource, false, 2 };

    // Playback State
    bool isLooping = false;
    double playbackSpeed = 1.0; // تحكم في السرعة

    // Metadata storage
    juce::StringPairArray metadata;

    // Audio Thumbnailing
    juce::AudioThumbnailCache thumbnailCache{ 5 }; // عدد الملفات المخزنة مؤقتًا
    juce::AudioThumbnail thumbnail{ 512, formatManager, thumbnailCache };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerAudio)
};