#include "PlayerAudio.h"

PlayerAudio::PlayerAudio()
{
    formatManager.registerBasicFormats();
}

PlayerAudio::~PlayerAudio()
{
    transportSource.setSource(nullptr);
}

void PlayerAudio::setLooping(bool shouldLoop)
{
    isLooping = shouldLoop;
    if (readerSource)
        readerSource->setLooping(shouldLoop);
    transportSource.setLooping(shouldLoop);
}

void PlayerAudio::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    resampleSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void PlayerAudio::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (transportSource.isPlaying())
    {
        // Check for A-B segment looping
        if (segmentLooping && loopEnd > loopStart)
        {
            double currentPos = transportSource.getCurrentPosition();
            if (currentPos >= loopEnd)
            {
                transportSource.setPosition(loopStart);
            }
        }
        resampleSource.getNextAudioBlock(bufferToFill);
    }
    else
    {
        bufferToFill.clearActiveBufferRegion();
    }
}

void PlayerAudio::releaseResources()
{
    transportSource.releaseResources();
    resampleSource.releaseResources();
}

void PlayerAudio::loadFile(const juce::File& file)
{
    currentFile = file;

    if (file.existsAsFile())
    {
        if (auto* reader = formatManager.createReaderFor(file))
        {
            transportSource.stop();
            transportSource.setSource(nullptr);
            readerSource.reset();

            // Save metadata before reader is destroyed
            metadata = reader->metadataValues;

            readerSource = std::make_unique<juce::AudioFormatReaderSource>(reader, true);
            readerSource->setLooping(isLooping);

            transportSource.setSource(readerSource.get(), 0, nullptr, reader->sampleRate);

            thumbnail.setSource(new juce::FileInputSource(file));

            transportSource.setLooping(isLooping);
            resampleSource.setResamplingRatio(playbackSpeed);
            
            // Reset A-B loop when loading new file
            clearLoopSegment();
            // Clear markers when loading new file
            clearMarkers();
        }
        else
        {
            metadata.clear();
        }
    }
}

void PlayerAudio::start()
{
    transportSource.start();
}

void PlayerAudio::stop()
{
    transportSource.stop();
}

void PlayerAudio::setPosition(double position)
{
    transportSource.setPosition(position);
}

void PlayerAudio::setGain(float gain)
{
    transportSource.setGain(gain);
}

double PlayerAudio::getLengthInSeconds() const
{
    if (readerSource != nullptr)
        return readerSource->getTotalLength() / readerSource->getAudioFormatReader()->sampleRate;
    return 0.0;
}

void PlayerAudio::setPlaybackSpeed(double newSpeed)
{
    if (newSpeed > 0.0)
    {
        playbackSpeed = newSpeed;
        resampleSource.setResamplingRatio(newSpeed);
    }
}

// A-B Loop Segment Functions
void PlayerAudio::setLoopStart(double startTime)
{
    loopStart = juce::jlimit(0.0, getLengthInSeconds(), startTime);
    if (loopEnd < loopStart)
        loopEnd = getLengthInSeconds();
}

void PlayerAudio::setLoopEnd(double endTime)
{
    loopEnd = juce::jlimit(0.0, getLengthInSeconds(), endTime);
    if (loopStart > loopEnd)
        loopStart = 0.0;
}

void PlayerAudio::clearLoopSegment()
{
    segmentLooping = false;
    loopStart = 0.0;
    loopEnd = 0.0;
}

void PlayerAudio::setSegmentLooping(bool shouldLoop)
{
    segmentLooping = shouldLoop;
    if (segmentLooping && loopEnd <= loopStart)
        loopEnd = getLengthInSeconds();
}

// Track Markers Functions
void PlayerAudio::addMarker(double time, const juce::String& name)
{
    juce::String markerName = name;
    if (markerName.isEmpty())
        markerName = "Marker " + juce::String(markers.size() + 1);
    
    markers.add(Marker(time, markerName));
}

void PlayerAudio::removeMarker(int index)
{
    if (juce::isPositiveAndBelow(index, markers.size()))
        markers.remove(index);
}

void PlayerAudio::clearMarkers()
{
    markers.clear();
}

void PlayerAudio::goToMarker(int index)
{
    if (juce::isPositiveAndBelow(index, markers.size()))
        transportSource.setPosition(markers[index].time);
}

// Session State Functions
PlayerAudio::SessionState PlayerAudio::getSessionState() const
{
    SessionState state;
    state.currentFile = currentFile;
    state.currentPosition = transportSource.getCurrentPosition();
    state.volume = transportSource.getGain();
    state.speed = playbackSpeed;
    state.isLooping = isLooping;
    
    // Save markers
    for (const auto& marker : markers)
        state.markerData.add({marker.time, marker.name});
    
    return state;
}

void PlayerAudio::restoreSessionState(const SessionState& state)
{
    if (state.currentFile.existsAsFile())
    {
        loadFile(state.currentFile);
        
        // Restore playback state after a short delay to allow file loading
        juce::Timer::callAfterDelay(100, [this, state]()
        {
            setPosition(state.currentPosition);
            setGain((float)state.volume);
            setPlaybackSpeed(state.speed);
            setLooping(state.isLooping);
        });
    }
    
    // Restore markers
    markers.clear();
    for (const auto& marker : state.markerData)
        markers.add(Marker(marker.first, marker.second));
}

juce::String PlayerAudio::getMetadataValue(const juce::String& key) const
{
    return metadata.getValue(key, "");
}
