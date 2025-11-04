#include "PlayerGUI.h"
#include "Wave.h"

PlayerGUI::PlayerGUI(PlayerAudio& audio, int id)
    : audioPlayer(audio), 
      playerId(id),
      wave(audio),
      setAButton("Set A"),
      setBButton("Set B"), 
      clearLoopButton("Clear Loop"),
      segmentLoopToggle("A-B Loop"),
      addMarkerButton("Add Marker"),
      clearMarkersButton("Clear Markers"),
      saveSessionButton("Save Session"),
      loadSessionButton("Load Session")
{
    // Image Loading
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

    // Button Setup Lambda
    auto setupButton = [&](juce::ImageButton& btn, const juce::Image& img)
        {
            btn.setImages(false, true, true,
                img, 1.0f, juce::Colours::transparentBlack,
                img, 0.7f, juce::Colours::transparentBlack,
                img, 0.3f, juce::Colours::transparentBlack);
            addAndMakeVisible(btn);
            btn.addListener(this);
        };

    // Button Initialization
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

    // A-B Loop Controls
    setAButton.addListener(this);
    addAndMakeVisible(setAButton);
    
    setBButton.addListener(this);
    addAndMakeVisible(setBButton);
    
    clearLoopButton.addListener(this);
    addAndMakeVisible(clearLoopButton);
    
    segmentLoopToggle.addListener(this);
    addAndMakeVisible(segmentLoopToggle);

    // Marker Controls
    addMarkerButton.addListener(this);
    addAndMakeVisible(addMarkerButton);
    
    clearMarkersButton.addListener(this);
    addAndMakeVisible(clearMarkersButton);
    
    markersComboBox.addListener(this);
    addAndMakeVisible(markersComboBox);
    updateMarkersComboBox();

    // Session Controls
    saveSessionButton.addListener(this);
    addAndMakeVisible(saveSessionButton);
    
    loadSessionButton.addListener(this);
    addAndMakeVisible(loadSessionButton);

    // Position Slider
    positionSlider.setRange(0.0, 1.0, 0.001);
    positionSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    positionSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    positionSlider.addListener(this);
    addAndMakeVisible(positionSlider);
    
    positionLabel.setText("00:00 / 00:00", juce::dontSendNotification);
    positionLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(positionLabel);

    // Volume and Speed Sliders
    volumeSlider.setRange(0.0, 1.0, 0.01);
    volumeSlider.setValue(0.5);
    volumeSlider.addListener(this);
    volumeSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    volumeSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 20);
    addAndMakeVisible(volumeSlider);

    speedSlider.setRange(0.5, 2.0, 0.01);
    speedSlider.setValue(1.0);
    speedSlider.addListener(this);
    speedSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    speedSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 20);
    addAndMakeVisible(speedSlider);

    // Waveform and Labels
    addAndMakeVisible(wave);
    addAndMakeVisible(titleLabel);
    addAndMakeVisible(artistLabel);
    addAndMakeVisible(durationLabel);
    addAndMakeVisible(playerIdLabel);

    // Style the labels
    titleLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    artistLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    durationLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    playerIdLabel.setColour(juce::Label::textColourId, juce::Colours::white);

    titleLabel.setText("Title: ", juce::dontSendNotification);
    artistLabel.setText("Artist: ", juce::dontSendNotification);
    durationLabel.setText("Duration: ", juce::dontSendNotification);
    playerIdLabel.setText("Player " + juce::String(playerId), juce::dontSendNotification);
    playerIdLabel.setFont(juce::Font(juce::FontOptions(16.0f, juce::Font::bold)));

    // Style buttons for professional look
    setAButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkblue);
    setBButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkred);
    clearLoopButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkgrey);
    addMarkerButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkgreen);
    clearMarkersButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkorange);
    saveSessionButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkcyan);
    loadSessionButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkviolet);

    // 🔹 Initialize animated background particles
    initializeParticles();

    // Start timer for position updates and animation
    startTimerHz(30);
    
    // Load last session on startup
    loadSession();
}

// 🔹 Initialize particles for animated background
void PlayerGUI::initializeParticles()
{
    particles.clear();
    particleSizes.clear();
    particleSpeeds.clear();
    
    // Create 30 random particles
    for (int i = 0; i < 30; ++i)
    {
        particles.add(juce::Point<float>(
            random.nextFloat() * getWidth(),
            random.nextFloat() * getHeight()
        ));
        particleSizes.add(10.0f + random.nextFloat() * 40.0f);
        particleSpeeds.add(0.5f + random.nextFloat() * 2.0f);
    }
}

void PlayerGUI::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds();
    
    // 🔹 Professional dark background
    juce::ColourGradient gradient(
        juce::Colour::fromRGB(45, 49, 58), 0, 0,
        juce::Colour::fromRGB(35, 38, 46), 0, (float)getHeight(),
        false
    );
    g.setGradientFill(gradient);
    g.fillAll();
    
    // Draw player ID header
    auto header = bounds.removeFromTop(30);
    g.setColour(juce::Colours::white.withAlpha(0.2f));
    g.fillRect(header);
    
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(juce::FontOptions(16.0f, juce::Font::bold)));
    g.drawText("Player " + juce::String(playerId), header, juce::Justification::centred);
    
    // 🔹 Animated background with moving gradient - LIGHTER COLORS
    juce::Colour baseColor = juce::Colour::fromHSV(
        std::sin(animationTime * 0.1f) * 0.1f + 0.6f,  // Moving Hue
        0.4f,  // LOWER saturation
        0.6f,  // HIGHER brightness
        1.0f   // alpha
    );
    
    juce::ColourGradient backgroundGradient(
        baseColor,
        bounds.getTopLeft().toFloat(),
        baseColor.brighter(0.3f),  // BRIGHTER instead of darker
        bounds.getBottomRight().toFloat(),
        false
    );
    
    g.setGradientFill(backgroundGradient);
    g.fillRect(bounds);
    
    // 🔹 Draw animated particles - LIGHTER COLORS
    for (int i = 0; i < particles.size(); ++i)
    {
        float particleAlpha = 0.3f + 0.3f * std::sin(animationTime + i * 0.5f);
        float size = particleSizes[i] * (0.8f + 0.4f * std::sin(animationTime * particleSpeeds[i]));
        
        g.setColour(juce::Colours::blue.withAlpha(particleAlpha));  // Darker BLUE
        g.fillEllipse(particles[i].x, particles[i].y, size, size);
        
        // Glow effect around particles
        g.setColour(juce::Colours::white.withAlpha(particleAlpha * 0.3f));
        g.drawEllipse(particles[i].x - 5, particles[i].y - 5, size + 10, size + 10, 2.0f);
    }
    
    // 🔹 Draw waves in background
    g.setColour(juce::Colours::white.withAlpha(0.1f));
    for (int i = 0; i < 3; ++i)
    {
        float waveOffset = animationTime * (i + 1) * 0.5f;
        float amplitude = 15.0f * (i + 1);
        
        juce::Path wavePath;
        wavePath.startNewSubPath(0, bounds.getHeight() / 2);
        
        for (int x = 0; x < bounds.getWidth(); x += 5)
        {
            float y = bounds.getHeight() / 2 + 
                     std::sin((x + waveOffset) * 0.02f) * amplitude *
                     std::sin(animationTime * 0.5f);
            wavePath.lineTo((float)x, y);
        }
        
        g.strokePath(wavePath, juce::PathStrokeType(2.0f));
    }
    
    // 🔹 Transparent layer to make UI more visible
    g.setColour(juce::Colours::black.withAlpha(0.4f));
    g.fillRect(bounds);
    
    // 🔹 Nice frame around the interface - LIGHTER COLOR
    g.setColour(juce::Colours::cornflowerblue.withAlpha(0.2f));  // LIGHTER BLUE
    g.drawRect(bounds, 2);
}

void PlayerGUI::resized()
{
    auto bounds = getLocalBounds();
    
    // Player ID header
    playerIdLabel.setBounds(bounds.removeFromTop(30));
    
    int y = 40;
    int height = 35;

    // Image Buttons (First Row)
    int buttonWidth = 80;
    loadButton.setBounds(20, y, buttonWidth, height);
    playBtn.setBounds(110, y, buttonWidth, height);
    pauseBtn.setBounds(200, y, buttonWidth, height);
    stopBtn.setBounds(290, y, buttonWidth, height);
    restartBtn.setBounds(380, y, buttonWidth, height);
    startBtn.setBounds(470, y, 60, height);
    endBtn.setBounds(540, y, 60, height);
    mute.setBounds(610, y, 60, height);
    loop.setBounds(680, y, 60, height);
    backwardBtn.setBounds(750, y, 60, height);
    forwardBtn.setBounds(820, y, 60, height);

    // A-B Loop Controls (Second Row)
    int loopY = y + height + 10;
    setAButton.setBounds(20, loopY, 80, 30);
    setBButton.setBounds(110, loopY, 80, 30);
    clearLoopButton.setBounds(200, loopY, 100, 30);
    segmentLoopToggle.setBounds(310, loopY, 100, 30);

    // Marker Controls (Third Row)
    int markerY = loopY + 40;
    addMarkerButton.setBounds(20, markerY, 100, 30);
    clearMarkersButton.setBounds(130, markerY, 100, 30);
    markersComboBox.setBounds(240, markerY, 200, 30);

    // Session Controls (Fourth Row)
    int sessionY = markerY + 40;
    saveSessionButton.setBounds(20, sessionY, 100, 30);
    loadSessionButton.setBounds(130, sessionY, 100, 30);

    // Position Slider
    int posY = sessionY + 40;
    positionSlider.setBounds(20, posY, getWidth() - 150, 30);
    positionLabel.setBounds(getWidth() - 120, posY, 100, 30);

    // Volume and Speed Sliders with labels
    int volumeY = posY + 40;
    
    // Volume Label and Slider
    juce::Label* volumeLabel = new juce::Label("volumeLabel", "Volume:");
    volumeLabel->setColour(juce::Label::textColourId, juce::Colours::white);
    volumeLabel->setBounds(20, volumeY, 80, 25);
    addAndMakeVisible(volumeLabel);
    volumeSlider.setBounds(100, volumeY, getWidth() - 120, 25);

    int speedY = volumeY + 35;
    
    // Speed Label and Slider  
    juce::Label* speedLabel = new juce::Label("speedLabel", "Speed:");
    speedLabel->setColour(juce::Label::textColourId, juce::Colours::white);
    speedLabel->setBounds(20, speedY, 80, 25);
    addAndMakeVisible(speedLabel);
    speedSlider.setBounds(100, speedY, getWidth() - 120, 25);

    // Waveform
    int waveY = speedY + 45;
    wave.setBounds(20, waveY, getWidth() - 40, 120);

    // Labels
    titleLabel.setBounds(20, waveY + 130, getWidth() - 40, 25);
    artistLabel.setBounds(20, waveY + 155, getWidth() - 40, 25);
    durationLabel.setBounds(20, waveY + 180, getWidth() - 40, 25);
    
    // 🔹 Reinitialize particles when window resizes
    initializeParticles();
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
            | juce::FileBrowserComponent::canSelectMultipleItems,
            [this](const juce::FileChooser& fc)
            {
                juce::Array<juce::File> files = fc.getResults();
                if (files.isEmpty())
                    return;

                for (auto f : files)
                {
                    if (!playlistFiles.contains(f))
                        playlistFiles.add(f);
                }

                if (!audioPlayer.isPlaying() && playlistFiles.size() > 0)
                {
                    loadTrackAtIndex(0);
                }

                rebuildPlaylistButtons();
            });
    }
    else if (button == &playBtn)
        audioPlayer.start();
    else if (button == &pauseBtn)
        audioPlayer.stop();
    else if (button == &stopBtn)
    {
        audioPlayer.stop();
        audioPlayer.setPosition(0.0);
        wave.repaint();
    }
    else if (button == &restartBtn)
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
    else if (button == &setAButton)
    {
        audioPlayer.setLoopStart(audioPlayer.getCurrentPosition());
        repaint();
    }
    else if (button == &setBButton)
    {
        audioPlayer.setLoopEnd(audioPlayer.getCurrentPosition());
        repaint();
    }
    else if (button == &clearLoopButton)
    {
        audioPlayer.clearLoopSegment();
        segmentLoopToggle.setToggleState(false, juce::dontSendNotification);
        repaint();
    }
    else if (button == &segmentLoopToggle)
    {
        audioPlayer.setSegmentLooping(segmentLoopToggle.getToggleState());
        repaint();
    }
    else if (button == &addMarkerButton)
    {
        double currentTime = audioPlayer.getCurrentPosition();
        audioPlayer.addMarker(currentTime);
        updateMarkersComboBox();
        repaint();
    }
    else if (button == &clearMarkersButton)
    {
        audioPlayer.clearMarkers();
        updateMarkersComboBox();
        repaint();
    }
    else if (button == &saveSessionButton)
    {
        saveSession();
    }
    else if (button == &loadSessionButton)
    {
        loadSession();
    }

    wave.repaint();
}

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
    else if (slider == &positionSlider)
    {
        double newPosition = positionSlider.getValue() * audioPlayer.getLengthInSeconds();
        audioPlayer.setPosition(newPosition);
        updatePositionDisplay();
    }
}

void PlayerGUI::comboBoxChanged(juce::ComboBox* comboBoxThatHasChanged)
{
    if (comboBoxThatHasChanged == &markersComboBox)
    {
        int selectedId = markersComboBox.getSelectedId();
        if (selectedId > 0)
        {
            // IDs start from 1, markers index from 0
            audioPlayer.goToMarker(selectedId - 1);
        }
    }
}

void PlayerGUI::timerCallback()
{
    updatePositionDisplay();
    
    // 🔹 Update animation time
    animationTime += 0.05f;
    if (animationTime > 100.0f)
        animationTime = 0.0f;
    
    // 🔹 Move particles in circular patterns
    for (int i = 0; i < particles.size(); ++i)
    {
        float angle = animationTime * particleSpeeds[i] + i * 0.1f;
        float radius = 80.0f + i * 8.0f;
        
        particles.getReference(i).x = getWidth() / 2 + 
                                    std::cos(angle) * radius * std::sin(animationTime * 0.2f);
        particles.getReference(i).y = getHeight() / 2 + 
                                    std::sin(angle) * radius * std::cos(animationTime * 0.2f);
        
        // Reset particles if they go off screen
        if (particles[i].x < -100 || particles[i].x > getWidth() + 100 ||
            particles[i].y < -100 || particles[i].y > getHeight() + 100)
        {
            particles.getReference(i).x = random.nextFloat() * getWidth();
            particles.getReference(i).y = random.nextFloat() * getHeight();
        }
    }
    
    // 🔹 Repaint for animated background
    repaint();
}

void PlayerGUI::updatePositionDisplay()
{
    double currentPos = audioPlayer.getCurrentPosition();
    double totalLength = audioPlayer.getLengthInSeconds();
    
    if (totalLength > 0.0)
    {
        positionSlider.setValue(currentPos / totalLength, juce::dontSendNotification);
        
        juce::String currentTime = formatTime(currentPos);
        juce::String totalTime = formatTime(totalLength);
        positionLabel.setText(currentTime + " / " + totalTime, juce::dontSendNotification);
    }
}

void PlayerGUI::updateMarkersComboBox()
{
    markersComboBox.clear();
    const auto& markers = audioPlayer.getMarkers();
    
    for (int i = 0; i < markers.size(); ++i)
    {
        juce::String itemText = markers[i].name + " (" + formatTime(markers[i].time) + ")";
        markersComboBox.addItem(itemText, i + 1);
    }
    
    markersComboBox.setTextWhenNothingSelected("No markers");
}

void PlayerGUI::saveSession()
{
    auto sessionState = audioPlayer.getSessionState();
    auto sessionFile = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                         .getChildFile("AudioPlayer/session.json");
    
    sessionFile.getParentDirectory().createDirectory();
    
    // Create a simple JSON structure
    juce::String json;
    json += "{\n";
    json += "  \"currentFile\": \"" + sessionState.currentFile.getFullPathName().replace("\"", "\\\"") + "\",\n";
    json += "  \"currentPosition\": " + juce::String(sessionState.currentPosition) + ",\n";
    json += "  \"volume\": " + juce::String(sessionState.volume) + ",\n";
    json += "  \"speed\": " + juce::String(sessionState.speed) + ",\n";
    json += "  \"isLooping\": " + juce::String(sessionState.isLooping ? "true" : "false") + ",\n";
    
    // Save markers as a simple array
    json += "  \"markers\": [\n";
    for (int i = 0; i < sessionState.markerData.size(); ++i)
    {
        json += "    { \"time\": " + juce::String(sessionState.markerData[i].first) + 
                ", \"name\": \"" + sessionState.markerData[i].second.replace("\"", "\\\"") + "\" }";
        if (i < sessionState.markerData.size() - 1)
            json += ",";
        json += "\n";
    }
    json += "  ]\n";
    json += "}";
    
    if (sessionFile.deleteFile())
    {
        juce::FileOutputStream stream(sessionFile);
        
        if (stream.openedOk())
        {
            stream.writeText(json, false, false, "\n");
        }
    }
}

void PlayerGUI::loadSession()
{
    auto sessionFile = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                         .getChildFile("AudioPlayer/session.json");
    
    if (sessionFile.existsAsFile())
    {
        juce::FileInputStream stream(sessionFile);
        
        if (stream.openedOk())
        {
            juce::String jsonContent = stream.readEntireStreamAsString();
            juce::var sessionVar = juce::JSON::parse(jsonContent);
            
            if (sessionVar.isObject())
            {
                auto obj = sessionVar.getDynamicObject();
                PlayerAudio::SessionState state;
                
                // Parse basic properties
                state.currentFile = juce::File(obj->getProperty("currentFile").toString());
                state.currentPosition = (double)obj->getProperty("currentPosition");
                state.volume = (double)obj->getProperty("volume");
                state.speed = (double)obj->getProperty("speed");
                state.isLooping = (bool)obj->getProperty("isLooping");
                
                // Parse markers array
                auto markersVar = obj->getProperty("markers");
                if (auto markersArray = markersVar.getArray())
                {
                    for (int i = 0; i < markersArray->size(); ++i)
                    {
                        auto markerVar = markersArray->getUnchecked(i);
                        if (markerVar.isObject())
                        {
                            auto markerObj = markerVar.getDynamicObject();
                            double time = (double)markerObj->getProperty("time");
                            juce::String name = markerObj->getProperty("name").toString();
                            state.markerData.add({time, name});
                        }
                    }
                }
                
                audioPlayer.restoreSessionState(state);
                updateMarkersComboBox();
                updateMetadataDisplay();
            }
        }
    }
}

juce::String PlayerGUI::formatTime(double seconds)
{
    int minutes = (int)(seconds / 60);
    int secs = (int)(seconds) % 60;
    return juce::String::formatted("%02d:%02d", minutes, secs);
}

void PlayerGUI::updateMetadataDisplay()
{
    const auto& metadata = audioPlayer.getMetadata();

    juce::String title = metadata.getValue("title", "");
    juce::String artist = metadata.getValue("artist", "");

    if (title.isEmpty()) title = metadata.getValue("TIT2", "");
    if (artist.isEmpty()) artist = metadata.getValue("TPE1", "");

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
    for (auto* btn : playlistButtons)
        removeChildComponent(btn);
    playlistButtons.clear();

    int y = 330;

    for (int i = 0; i < playlistFiles.size(); ++i)
    {
        auto* btn = new juce::TextButton(playlistFiles[i].getFileNameWithoutExtension());
        btn->onClick = [this, i]() { loadTrackAtIndex(i); };

        btn->setBounds(800, y, 250, 30);
        y += 35;

        addAndMakeVisible(btn);
        playlistButtons.add(btn);
    }

    resized();
}

void PlayerGUI::loadTrackAtIndex(int index)
{
    if (juce::isPositiveAndBelow(index, playlistFiles.size()))
    {
        audioPlayer.loadFile(playlistFiles[index]);
        audioPlayer.start();
        updateMetadataDisplay();

        for (int i = 0; i < playlistButtons.size(); ++i)
        {
            playlistButtons[i]->setColour(
                juce::TextButton::buttonColourId,
                i == index ? juce::Colours::green : juce::Colours::grey);
        }
    }
}
