#include "Wave.h"

Wave::Wave(PlayerAudio& audio)
    : audioPlayer(audio), thumbnail(audio.getAudioThumbnail()) // bind الصوت مع الموجة
{
    thumbnail.addChangeListener(this); // نستمع لتغييرات الموجة
    startTimerHz(30);                  // تحديث المؤشر 30 مرة في الثانية
}

Wave::~Wave()
{
    thumbnail.removeChangeListener(this); // تنظيف الاشتراك عند حذف المكون
}

void Wave::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);       // الخلفية سوداء
    g.setColour(juce::Colours::greenyellow);
    thumbnail.drawChannels(g, getLocalBounds(), 0.0, thumbnail.getTotalLength(), 1.0f); // رسم الموجة
    drawPlayhead(g); // ارسم المؤشر الأحمر
}

void Wave::drawPlayhead(juce::Graphics& g)
{
    auto duration = (float)audioPlayer.getLengthInSeconds(); // مدة الملف
    if (duration > 0.0f)
    {
        auto currentPos = (float)audioPlayer.getCurrentPosition(); // المكان الحالي
        auto playheadX = (currentPos / duration) * (float)getWidth(); // نسبة المؤشر
        g.setColour(juce::Colours::red);
        g.drawRect(playheadX, 0.0f, 2.0f, (float)getHeight()); // ارسم الخط الأحمر
    }
}

void Wave::changeListenerCallback(juce::ChangeBroadcaster* source)
{
    if (source == &thumbnail)
        repaint(); // الموجة جاهزة، أعد رسمها
}

void Wave::timerCallback()
{
    if (audioPlayer.isPlaying())
        repaint(); // الصوت شغال، حدث المؤشر الأحمر
}
