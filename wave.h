#pragma once

#include <JuceHeader.h>
#include "PlayerAudio.h"

// الكلاس Wave مسؤول عن عرض الموجة ومؤشر التشغيل الأحمر
class Wave : public juce::Component,
    public juce::ChangeListener,  // للاستماع لتغيرات AudioThumbnail
    public juce::Timer           // لتحديث المؤشر باستمرار
{
public:
    Wave(PlayerAudio& audio);   // constructor
    ~Wave() override;

    void paint(juce::Graphics& g) override;

    void changeListenerCallback(juce::ChangeBroadcaster* source) override;
    void timerCallback() override;

private:
    void drawPlayhead(juce::Graphics& g);  // رسم المؤشر الأحمر

    PlayerAudio& audioPlayer;              // ربط مع PlayerAudio
    juce::AudioThumbnail& thumbnail;       // كائن الموجة

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Wave)
};
