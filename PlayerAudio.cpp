#include "PlayerAudio.h"

PlayerAudio::PlayerAudio()
{
    formatManager.registerBasicFormats();
    // ✅ مفيش داعي نستدعي setSource هنا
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
    // ✅ نجهز المصدر الأساسي
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);

    // ✅ نجهز فلتر السرعة اللي بيقرأ من transportSource
    resampleSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void PlayerAudio::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    // ✅ لو الصوت شغال، نقرأ من resampleSource عشان السرعة تتطبق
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

void PlayerAudio::loadFile(const juce::File& file)
{
    if (file.existsAsFile())
    {
        if (auto* reader = formatManager.createReaderFor(file))
        {
            // ✅ نوقف أي تشغيل قديم
            transportSource.stop();
            transportSource.setSource(nullptr);
            readerSource.reset();

            // ✅ نقرأ الملف
            readerSource = std::make_unique<juce::AudioFormatReaderSource>(reader, true);
            readerSource->setLooping(isLooping);

            // ✅ نربط المصدر بالـ transport
            transportSource.setSource(readerSource.get(), 0, nullptr, reader->sampleRate);

            // ✅ هذا السطر يربط الملف الصوتي بالـ thumbnail
            thumbnail.setSource(new juce::FileInputSource(file));

            // ✅ السرعة والـ looping
            transportSource.setLooping(isLooping);
            resampleSource.setResamplingRatio(playbackSpeed); // 👈 نخلي السرعة تفضل مظبوطة حتى بعد التحميل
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
        playbackSpeed = newSpeed; // ✅ نخزن القيمة
        resampleSource.setResamplingRatio(newSpeed); // ✅ دي اللي فعلاً بتغير السرعة
    }
}

