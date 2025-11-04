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
    double getLengthInSeconds() const;

    // --- File and Metadata ---
    void loadFile(const juce::File& file);

    const juce::File& getCurrentFile() const { return currentFile; }
    void setLooping(bool shouldLoop);

    // Metadata Getters
    const juce::StringPairArray& getMetadata() const { return metadata; }
    juce::String getMetadataValue(const juce::String& key) const;

    // --- A-B Loop Segment ---
    void setLoopStart(double startTime);
    void setLoopEnd(double endTime);
    void clearLoopSegment();
    bool isSegmentLooping() const { return segmentLooping; }
    void setSegmentLooping(bool shouldLoop);
    double getLoopStart() const { return loopStart; }
    double getLoopEnd() const { return loopEnd; }

    // --- Track Markers ---
    struct Marker
    {
        double time = 0.0;
        juce::String name;
        juce::Colour color;
        
        Marker() = default; // Default constructor for JUCE arrays
        Marker(double t, const juce::String& n = "", juce::Colour c = juce::Colours::yellow) 
            : time(t), name(n), color(c) {}
    };
    
    void addMarker(double time, const juce::String& name = "");
    void removeMarker(int index);
    void clearMarkers();
    void goToMarker(int index);
    const juce::Array<Marker>& getMarkers() const { return markers; }
    int getNumMarkers() const { return markers.size(); }

    // --- Session State ---
    struct SessionState
    {
        juce::File currentFile;
        double currentPosition = 0.0;
        double volume = 1.0;
        double speed = 1.0;
        bool isLooping = false;
        juce::Array<std::pair<double, juce::String>> markerData;
    };
    
    SessionState getSessionState() const;
    void restoreSessionState(const SessionState& state);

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
    double playbackSpeed = 1.0;

    // A-B Loop Segment
    bool segmentLooping = false;
    double loopStart = 0.0;
    double loopEnd = 0.0;

    // Track Markers
    juce::Array<Marker> markers;

    // Metadata storage
    juce::StringPairArray metadata;

    // Audio Thumbnailing
    juce::AudioThumbnailCache thumbnailCache{ 5 };
    juce::AudioThumbnail thumbnail{ 512, formatManager, thumbnailCache };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerAudio)
};
