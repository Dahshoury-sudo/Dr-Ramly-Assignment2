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

// ✅ (صحيح) هذا الكود يجعل السرعة تعمل
void PlayerAudio::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (transportSource.isPlaying())
        resampleSource.getNextAudioBlock(bufferToFill);
    else
        bufferToFill.clearActiveBufferRegion();
}

void PlayerAudio::releaseResources()
{
    transportSource.releaseResources();
    resampleSource.releaseResources();
}

// ==========================================================
// 🔴 دالة loadFile المعدلة (هنا الحل) 🔴
// ==========================================================
void PlayerAudio::loadFile(const juce::File& file)
{
    // ✅ (الإضافة الأولى) يجب تخزين الملف الحالي
    currentFile = file;

    if (file.existsAsFile())
    {
        if (auto* reader = formatManager.createReaderFor(file))
        {
            transportSource.stop();
            transportSource.setSource(nullptr);
            readerSource.reset();

            // ✅ (الإضافة الثانية) هذا هو السطر الذي يحل مشكلة الميتاداتا
            // احفظ الميتاداتا *قبل* أن يختفي الـ reader
            metadata = reader->metadataValues;

            readerSource = std::make_unique<juce::AudioFormatReaderSource>(reader, true);
            readerSource->setLooping(isLooping);

            transportSource.setSource(readerSource.get(), 0, nullptr, reader->sampleRate);

            thumbnail.setSource(new juce::FileInputSource(file));

            transportSource.setLooping(isLooping);
            resampleSource.setResamplingRatio(playbackSpeed);
        }
        else
        {
            // إذا فشل القارئ، قم بمسح الميتاداتا القديمة
            metadata.clear();
        }
    }
}

// (باقي الدوال كما هي - صحيحة)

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