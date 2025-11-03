#pragma once

#include <JuceHeader.h>
#include "PlayerAudio.h"
#include "Wave.h"

class PlayerGUI : public juce::Component,
    public juce::Button::Listener,
    public juce::Slider::Listener
{
public:
    // ✅ Constructor
    PlayerGUI(PlayerAudio& audio);

    // ✅ Override دوال JUCE
    void paint(juce::Graphics& g) override;
    void resized() override;
    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;

private:
    // ✅ مرجع على PlayerAudio
    PlayerAudio& audioPlayer;

    // ✅ أزرار التحكم
    juce::ImageButton loadButton;
    juce::ImageButton playBtn;
    juce::ImageButton pauseBtn;
    juce::ImageButton stopBtn;
    juce::ImageButton restartBtn;
    juce::ImageButton startBtn;
    juce::ImageButton endBtn;
    juce::ImageButton mute;
    juce::ImageButton loop;
    juce::ImageButton forwardBtn;   // ⏩
    juce::ImageButton backwardBtn;  // ⏪

    // ✅ صور الأزرار
    juce::Image imgLoad;
    juce::Image imgPlay;
    juce::Image imgPause;
    juce::Image imgStop;
    juce::Image imgRestart;
    juce::Image imgStart;
    juce::Image imgEnd;
    juce::Image imgMute;
    juce::Image imgLoop;
    juce::Image imgforward;
    juce::Image imgbackward;



    // ✅ عناصر إضافية (الموجة والسلايدرات)
    juce::Slider volumeSlider;
    juce::Slider speedSlider;
    Wave wave;

    // ✅ حالة الصوت والتكرار
    bool isMuted = false;
    bool isLooping = false;
    float previousVolume = 0.5f;

    // ✅ لاختيار الملفات
    std::unique_ptr<juce::FileChooser> fileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};

