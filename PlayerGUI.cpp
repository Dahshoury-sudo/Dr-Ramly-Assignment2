// PlayerGUI.cpp

#include "PlayerGUI.h"
#include "Wave.h"

// =======================
// Constructor (COMBINED LOGIC)
// =======================
PlayerGUI::PlayerGUI(PlayerAudio& audio)
    : audioPlayer(audio), wave(audio)
{
    // ... (All constructor body remains the same) ...
    // 1. Image Loading
    imgLoad = juce::ImageFileFormat::loadFrom(BinaryData::downloading_png, BinaryData::downloading_pngSize);
    imgPlay = juce::ImageFileFormat::loadFrom(BinaryData::music_png, BinaryData::music_pngSize);
    imgPause = juce::ImageFileFormat::loadFrom(BinaryData::pause_png, BinaryData::pause_pngSize);
    imgRestart = juce::ImageFileFormat::loadFrom(BinaryData::restart_png, BinaryData::restart_pngSize);
    imgStart = juce::ImageFileFormat::loadFrom(BinaryData::walk_png, BinaryData::walk_pngSize);
    imgEnd = juce::ImageFileFormat::loadFrom(BinaryData::walking_png, BinaryData::walking_pngSize);
    imgMute = juce::ImageFileFormat::loadFrom(BinaryData::mute_png, BinaryData::mute_pngSize);
    imgLoop = juce::ImageFileFormat::loadFrom(BinaryData::refresh_png, BinaryData::refresh_pngSize);
    imgbackward = juce::ImageFileFormat::loadFrom(BinaryData::previous_png, BinaryData::previous_pngSize);
    imgforward = juce::ImageFileFormat::loadFrom(BinaryData::next_png, BinaryData::next_pngSize);

    // ... (Omitted commented-out block) ...

    // 2. Button Setup Lambda
    auto setupButton = [&](juce::ImageButton& btn, const juce::Image& img)
        {
            btn.setImages(false, true, true,
                img, 1.0f, juce::Colours::transparentBlack,
                img, 0.7f, juce::Colours::transparentBlack,
                img, 0.3f, juce::Colours::transparentBlack);
            addAndMakeVisible(btn);
            btn.addListener(this);
        };

    // 3. Button Initialization
    setupButton(loadButton, imgLoad);
    setupButton(playBtn, imgPlay);
    setupButton(pauseBtn, imgPause);
    setupButton(stopBtn, imgPause);
    setupButton(restartBtn, imgRestart);
    setupButton(startBtn, imgStart);
    setupButton(endBtn, imgEnd);
    setupButton(mute, imgMute);
    setupButton(loop, imgLoop);
    setupButton(backwardBtn, imgbackward);
    setupButton(forwardBtn, imgforward);

    // NOTE: Make sure the following TextButtons are also added, assuming they exist in the header
    // Since these were likely intended as *TextButtons* in the header, they should be initialized as such
    // and added here. Since the header cleanup, we'll assume they are declared in the header.
    // However, they *must* be added to a listener if you want them to work!
    /*
    addAndMakeVisible(restartButton);
    addAndMakeVisible(stopButton);
    addAndMakeVisible(playButton);
    addAndMakeVisible(endButton);
    */

    // 4. Sliders
    volumeSlider.setRange(0.0, 1.0, 0.01);
    volumeSlider.setValue(0.5);
    volumeSlider.addListener(this);
    addAndMakeVisible(volumeSlider);

    speedSlider.setRange(0.5, 2.0, 0.01);
    speedSlider.setValue(1.0);
    speedSlider.addListener(this);
    addAndMakeVisible(speedSlider);

    // 5. Waveform and Labels
    addAndMakeVisible(wave);
    addAndMakeVisible(titleLabel);
    addAndMakeVisible(artistLabel);
    addAndMakeVisible(durationLabel);

    titleLabel.setText("Title: ", juce::dontSendNotification);
    artistLabel.setText("Artist: ", juce::dontSendNotification);
    durationLabel.setText("Duration: ", juce::dontSendNotification);
}

// =======================
// paint
// =======================
void PlayerGUI::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::darkgrey);
}

// =======================
// resized
// =======================
void PlayerGUI::resized()
{
    int y = 20;
    int height = 35;

    // Image Buttons (First Row)
    loadButton.setBounds(20, y, 80, height);
    playBtn.setBounds(120, y, 80, height);
    pauseBtn.setBounds(220, y, 80, height);
    stopBtn.setBounds(320, y, 80, height);
    restartBtn.setBounds(420, y, 80, height);
    startBtn.setBounds(520, y, 60, height);
    endBtn.setBounds(600, y, 60, height);
    mute.setBounds(680, y, 60, height);
    loop.setBounds(780, y, 60, height);
    backwardBtn.setBounds(880, y, 60, height);
    forwardBtn.setBounds(980, y, 60, height);

    // Text Buttons 
    // NOTE: If these buttons exist, they need to be added to the listener!
    /*
    restartButton.setBounds(140, y + height + 5, 80, 40);
    stopButton.setBounds(240, y + height + 5, 80, 40);
    playButton.setBounds(340, y + height + 5, 80, 40);
    endButton.setBounds(440, y + height + 5, 80, 40);
    */

    // Sliders
    volumeSlider.setBounds(20, y + height + 60, getWidth() - 40, 30);
    speedSlider.setBounds(20, y + height + 110, getWidth() - 40, 30);

    // Waveform
    int waveY = y + height + 150;
    wave.setBounds(20, waveY, getWidth() - 40, 120);

    // Labels
    titleLabel.setBounds(20, 330, getWidth() - 40, 25);
    artistLabel.setBounds(20, 360, getWidth() - 40, 25);
    durationLabel.setBounds(20, 390, getWidth() - 40, 25);
}

// =======================
// buttonClicked
// =======================
void PlayerGUI::buttonClicked(juce::Button* button)
{
    if (button == &loadButton)
    {
        fileChooser = std::make_unique<juce::FileChooser>(
            "Select audio files...",
            juce::File{},
            "*.wav;*.mp3");

        fileChooser->launchAsync(
            juce::FileBrowserComponent::openMode
            | juce::FileBrowserComponent::canSelectFiles
            | juce::FileBrowserComponent::canSelectMultipleItems,
            [this](const juce::FileChooser& fc)
            {
                juce::Array<juce::File> files = fc.getResults();
                if (files.isEmpty())
                    return;

                // Add all selected files to playlist (avoid duplicates)
                for (auto f : files)
                {
                    if (!playlistFiles.contains(f))
                        playlistFiles.add(f);
                }

                // Automatically play the first song if nothing is playing
                if (!audioPlayer.isPlaying() && playlistFiles.size() > 0)
                {
                    loadTrackAtIndex(0);
                }

                // Update playlist UI
                rebuildPlaylistButtons();
            });
    }
    // --- Combined Play/Pause/Stop Logic ---
    else if (button == &playBtn)
        audioPlayer.start();

    else if (button == &pauseBtn)
        audioPlayer.stop();

    else if (button == &stopBtn /* || button == &stopButton */) // Assuming stopBtn handles it all
    {
        audioPlayer.stop();
        audioPlayer.setPosition(0.0);
        wave.repaint();
    }

    // --- Restart/Seek Logic ---
    else if (button == &restartBtn /* || button == &restartButton */)
    {
        audioPlayer.setPosition(0.0);
        audioPlayer.start();
    }
    else if (button == &startBtn)
    {
        audioPlayer.setPosition(0.0);
        wave.repaint();
    }
    else if (button == &endBtn)
    {
        audioPlayer.setPosition(audioPlayer.getLengthInSeconds());
        wave.repaint();
    }

    // --- Mute/Loop/Skip Logic ---
    else if (button == &mute)
    {
        isMuted = !isMuted;
        audioPlayer.setGain(isMuted ? 0.0f : previousVolume);
    }
    else if (button == &loop)
    {
        isLooping = !isLooping;
        audioPlayer.setLooping(isLooping);
    }
    else if (button == &forwardBtn)
    {
        double newPos = audioPlayer.getCurrentPosition() + 10.0;
        if (newPos < audioPlayer.getLengthInSeconds())
            audioPlayer.setPosition(newPos);
        else
            audioPlayer.setPosition(audioPlayer.getLengthInSeconds());
    }
    else if (button == &backwardBtn)
    {
        double newPos = audioPlayer.getCurrentPosition() - 10.0;
        if (newPos > 0)
            audioPlayer.setPosition(newPos);
        else
            audioPlayer.setPosition(0);
    }

    wave.repaint();
}

// =======================
// sliderValueChanged 
// =======================
void PlayerGUI::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volumeSlider)
    {
        previousVolume = (float)slider->getValue();
        audioPlayer.setGain(previousVolume);
    }
    else if (slider == &speedSlider)
    {
        audioPlayer.setPlaybackSpeed((float)slider->getValue());
    }
}


// 🔹 updateMetadataDisplay
void PlayerGUI::updateMetadataDisplay()
{
    const auto& metadata = audioPlayer.getMetadata();

    juce::String title = metadata.getValue("title", "");
    juce::String artist = metadata.getValue("artist", "");

    // Try common ID3 tag names
    if (title.isEmpty()) title = metadata.getValue("TIT2", "");
    if (artist.isEmpty()) artist = metadata.getValue("TPE1", "");

    // If title is still empty → use filename as fallback
    if (title.isEmpty())
    {
        auto file = audioPlayer.getCurrentFile();
        if (file.existsAsFile())
            title = file.getFileNameWithoutExtension();
        else
            title = "Unknown Title";
    }

    if (artist.isEmpty())
        artist = "Unknown Artist";

    titleLabel.setText("Title: " + title, juce::dontSendNotification);
    artistLabel.setText("Artist: " + artist, juce::dontSendNotification);

    double duration = audioPlayer.getLengthInSeconds();
    durationLabel.setText("Duration: " + juce::String(duration, 2) + " sec", juce::dontSendNotification);
}

// 🔹 rebuildPlaylistButtons
void PlayerGUI::rebuildPlaylistButtons()
{
    // Remove old playlist buttons
    for (auto* btn : playlistButtons)
        removeChildComponent(btn);
    playlistButtons.clear();

    int y = 330; // position below volume slider

    // Create a button for each song
    for (int i = 0; i < playlistFiles.size(); ++i)
    {
        auto* btn = new juce::TextButton(playlistFiles[i].getFileNameWithoutExtension());
        btn->onClick = [this, i]() { loadTrackAtIndex(i); };

        btn->setBounds(800, y, 250, 30);
        y += 35;

        addAndMakeVisible(btn);
        playlistButtons.add(btn);
    }

    resized(); // ensure they display properly
}

void PlayerGUI::loadTrackAtIndex(int index)
{
    if (juce::isPositiveAndBelow(index, playlistFiles.size()))
    {
        audioPlayer.loadFile(playlistFiles[index]);
        audioPlayer.start();
        updateMetadataDisplay();

        // Highlight the selected button
        for (int i = 0; i < playlistButtons.size(); ++i)
        {
            playlistButtons[i]->setColour(
                juce::TextButton::buttonColourId,
                i == index ? juce::Colours::green : juce::Colours::grey);
        }
    }
}