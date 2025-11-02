#include "PlayerGUI.h"

PlayerGUI::PlayerGUI(PlayerAudio& audio) : audioPlayer(audio)
{
    for (auto* btn : { &loadButton, &restartButton, &stopButton, &playButton, &endButton })
    {
        btn->addListener(this);
        addAndMakeVisible(btn);
    }

    volumeSlider.setRange(0.0, 1.0, 0.01);
    volumeSlider.setValue(0.5);
    volumeSlider.addListener(this);
    addAndMakeVisible(volumeSlider);

    // 🔹 Add and style labels
    addAndMakeVisible(titleLabel);
    addAndMakeVisible(artistLabel);
    addAndMakeVisible(durationLabel);

    titleLabel.setText("Title: ", juce::dontSendNotification);
    artistLabel.setText("Artist: ", juce::dontSendNotification);
    durationLabel.setText("Duration: ", juce::dontSendNotification);
}

void PlayerGUI::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::darkgrey);
}

void PlayerGUI::resized()
{
    int y = 20;
    loadButton.setBounds(20, y, 100, 40);
    restartButton.setBounds(140, y, 80, 40);
    stopButton.setBounds(240, y, 80, 40);
    playButton.setBounds(340, y, 80, 40);
    endButton.setBounds(440, y, 80, 40);

    volumeSlider.setBounds(20, 100, getWidth() - 40, 30);

    titleLabel.setBounds(20, 150, getWidth() - 40, 25);
    artistLabel.setBounds(20, 180, getWidth() - 40, 25);
    durationLabel.setBounds(20, 210, getWidth() - 40, 25);
}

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
            | juce::FileBrowserComponent::canSelectMultipleItems, // 🟢 allow multiple
            [this](const juce::FileChooser& fc)
            {
                juce::Array<juce::File> files = fc.getResults();
                if (files.isEmpty())
                    return;

                // 🟢 Add all selected files to playlist (avoid duplicates)
                for (auto f : files)
                {
                    if (!playlistFiles.contains(f))
                        playlistFiles.add(f);
                }

                // 🟢 Automatically play the first song if nothing is playing
                if (!audioPlayer.isPlaying() && playlistFiles.size() > 0)
                {
                    loadTrackAtIndex(0);
                }

                // 🟢 Update playlist UI
                rebuildPlaylistButtons();
            });

    }
    else if (button == &restartButton)
    {
        audioPlayer.setPosition(0.0);
        audioPlayer.start();
    }
    else if (button == &stopButton)
    {
        audioPlayer.stop();
    }
    else if (button == &playButton)
    {
        audioPlayer.start();
    }
    else if (button == &endButton)
    {
        double length = audioPlayer.getLengthInSeconds();
        audioPlayer.setPosition(length);
    }
}

void PlayerGUI::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volumeSlider)
        audioPlayer.setGain((float)slider->getValue());
}

// 🔹 New function
void PlayerGUI::updateMetadataDisplay()
{
    const auto& metadata = audioPlayer.getMetadata();

    juce::String title = metadata.getValue("title", "");
    juce::String artist = metadata.getValue("artist", "");

    // Try common ID3 tag names
    if (title.isEmpty())  title = metadata.getValue("TIT2", "");
    if (artist.isEmpty()) artist = metadata.getValue("TPE1", "");

    // 🟢 If title is still empty → use filename as fallback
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

void PlayerGUI::rebuildPlaylistButtons()
{
    // Remove old playlist buttons
    for (auto* btn : playlistButtons)
        removeChildComponent(btn);
    playlistButtons.clear();

    int y = 180; // position below volume slider

    // Create a button for each song
    for (int i = 0; i < playlistFiles.size(); ++i)
    {
        auto* btn = new juce::TextButton(playlistFiles[i].getFileNameWithoutExtension());
        btn->onClick = [this, i]() { loadTrackAtIndex(i); };

        btn->setBounds(450, y, 250, 30);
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

        // 🔹 Highlight the selected button
        for (int i = 0; i < playlistButtons.size(); ++i)
        {
            playlistButtons[i]->setColour(
                juce::TextButton::buttonColourId,
                i == index ? juce::Colours::green : juce::Colours::grey);
        }
    }
}
