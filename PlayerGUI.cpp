##include "PlayerGUI.h"

PlayerGUI::PlayerGUI(PlayerAudio & audio) : audioPlayer(audio)
{
    for (auto* btn : { &loadButton,  &playBtn, &pauseBtn, &stopBtn, &restartBtn, &startBtn, &endBtn,&mute,&loop }) {
        btn->addListener(this);
        addAndMakeVisible(btn);
    }
    // إعداد سلايدر السرعة Speed Slider
    speedSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    speedSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    speedSlider.setRange(0.5, 2.0, 0.01);   // من نص السرعة لضعفها
    speedSlider.setValue(1.0);              // السرعة الطبيعية
    speedSlider.addListener(this);
    addAndMakeVisible(speedSlider);

    volumeSlider.setRange(0.0, 1.0, 0.01);
    volumeSlider.setValue(0.5);
    volumeSlider.addListener(this);
    addAndMakeVisible(volumeSlider);
}

void PlayerGUI::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::darkgrey);
}

void PlayerGUI::resized()
{
    int y = 20;
    int x = 20;
    int width = 80;
    int height = 40;
    int spacing = 10;
    loadButton.setBounds(20, 20, 80, 35);
    playBtn.setBounds(120, 20, 80, 35);
    pauseBtn.setBounds(220, 20, 80, 35);
    stopBtn.setBounds(320, 20, 80, 35);
    restartBtn.setBounds(420, 20, 80, 35);
    startBtn.setBounds(520, 20, 60, 35);
    endBtn.setBounds(600, 20, 60, 35);
    mute.setBounds(680, 20, 80, 35);
    loop.setBounds(860, 20, 100, 35);


    volumeSlider.setBounds(20, y + height + 40, getWidth() - 40, 30);
    // تحكم في السرعه
    speedSlider.setBounds(20, y + height + 90, getWidth() - 40, 30);

}

void PlayerGUI::buttonClicked(juce::Button* button)
{
    if (button == &loadButton)
    {
        fileChooser = std::make_unique<juce::FileChooser>(
            "Select audio file...", juce::File{}, "*.wav;*.mp3");

        fileChooser->launchAsync(
            juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& fc)
            {
                auto file = fc.getResult();
                if (file.existsAsFile())
                {
                    audioPlayer.loadFile(file);
                }
            });
    }
    else if (button == &playBtn) audioPlayer.start();
    else if (button == &pauseBtn) audioPlayer.stop();
    else if (button == &restartBtn)
    {
        audioPlayer.setPosition(0.0);
        audioPlayer.start();
    }
    else if (button == &startBtn) audioPlayer.setPosition(0.0);
    else if (button == &endBtn) audioPlayer.setPosition(audioPlayer.getLengthInSeconds());
    else if (button == &stopBtn)
    {
        audioPlayer.stop();
        audioPlayer.setPosition(0.0);
    }
    else if (button == &mute)
    {
        if (!isMuted)
        {
            previousVolume = getVolume();     // خزن الصوت الحالي
            setVolume(0.0f);                  // كتم الصوت
            mute.setButtonText("Unmute");
            isMuted = true;
        }
        else
        {
            setVolume(previousVolume);        // رجّع الصوت القديم
            mute.setButtonText("Mute");
            isMuted = false;
        }
    }
    else if (button == &loop)
    {
        isLooping = !isLooping;

        audioPlayer.setLooping(isLooping);

        loop.setButtonText(isLooping ? "Loop: ON" : "Loop: OFF");
    }
}

void PlayerGUI::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volumeSlider)
    {
        audioPlayer.setGain((float)slider->getValue());
    }
    else if (slider == &speedSlider)
    {
        audioPlayer.setPlaybackSpeed(speedSlider.getValue());
    }


}