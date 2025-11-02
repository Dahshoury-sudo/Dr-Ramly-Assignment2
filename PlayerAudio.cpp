#include "PlayerAudio.h"

juce::String PlayerAudio::getMetadataValue(const juce::String& key) const
{
    // Case-insensitive search for "title", "artist", etc.
    for (auto k : metadata.getAllKeys())
    {
        if (k.equalsIgnoreCase(key))
            return metadata[k];
    }
    return {};
}


PlayerAudio::PlayerAudio()
{
    formatManager.registerBasicFormats();
    transportSource.setSource(nullptr);
}

PlayerAudio::~PlayerAudio()
{
    transportSource.setSource(nullptr);
}

void PlayerAudio::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void PlayerAudio::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (transportSource.isPlaying())
        transportSource.getNextAudioBlock(bufferToFill);
    else
        bufferToFill.clearActiveBufferRegion();
}

void PlayerAudio::releaseResources()
{
    transportSource.releaseResources();
}

void PlayerAudio::loadFile(const juce::File& file)
{
	currentFile = file;
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(file));
    if (file.existsAsFile())
    {
        if (auto* reader = formatManager.createReaderFor(file))
        {
            transportSource.stop();
            transportSource.setSource(nullptr);
            readerSource.reset();

            // 🔹 Save metadata
            metadata = reader->metadataValues;

            readerSource = std::make_unique<juce::AudioFormatReaderSource>(reader, true);
            transportSource.setSource(readerSource.get(), 0, nullptr, reader->sampleRate);
        }
    }

    if (reader != nullptr)
    {
        metadata = reader->metadataValues;

        DBG("=== Metadata Keys ===");
        for (auto key : metadata.getAllKeys())
            DBG(key << " = " << metadata[key]);
    }
    else
    {
        DBG("Reader is null!");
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
