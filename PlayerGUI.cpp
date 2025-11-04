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

    // Button Initialization - إزالة STOP button
    setupButton(loadButton, imgLoad);
    setupButton(playBtn, imgPlay);
    setupButton(pauseBtn, imgPause);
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

    // 🔹 Volume and Speed Sliders - SMALLER SIZE with PARTICLE COLORS
    volumeSlider.setRange(0.0, 1.0, 0.01);
    volumeSlider.setValue(0.5);
    volumeSlider.addListener(this);
    volumeSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    volumeSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0); // إزالة TextBox
    volumeSlider.setColour(juce::Slider::thumbColourId, juce::Colours::cyan);
    volumeSlider.setColour(juce::Slider::trackColourId, juce::Colours::cyan.withAlpha(0.6f));
    addAndMakeVisible(volumeSlider);

    speedSlider.setRange(0.5, 2.0, 0.01);
    speedSlider.setValue(1.0);
    speedSlider.addListener(this);
    speedSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    speedSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0); // إزالة TextBox
    speedSlider.setColour(juce::Slider::thumbColourId, juce::Colours::orange);
    speedSlider.setColour(juce::Slider::trackColourId, juce::Colours::orange.withAlpha(0.6f));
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

    // 🔹 Initialize animated background particles with ENHANCED GLOW
    initializeParticles();

    // Start timer for position updates and animation
    startTimerHz(30);

    // Load last session on startup
    loadSession();
}

// 🔹 Initialize particles for animated background with ENHANCED GLOW
void PlayerGUI::initializeParticles()
{
    particles.clear();
    particleSizes.clear();
    particleSpeeds.clear();
    particleColors.clear();

    // Create 25 random particles with vibrant colors
    for (int i = 0; i < 25; ++i)
    {
        particles.add(juce::Point<float>(
            random.nextFloat() * getWidth(),
            random.nextFloat() * getHeight()
        ));
        particleSizes.add(15.0f + random.nextFloat() * 35.0f); // أحجام أكبر
        particleSpeeds.add(0.3f + random.nextFloat() * 1.5f);

        // ألوان زاهية ومتوهجة
        float hue = random.nextFloat();
        particleColors.add(juce::Colour::fromHSV(hue, 0.9f, 1.0f, 1.0f));
    }
}

void PlayerGUI::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds();

    // 🔹 Professional dark background
    juce::ColourGradient gradient(
        juce::Colour::fromRGB(30, 32, 40), 0, 0,
        juce::Colour::fromRGB(20, 22, 30), 0, (float)getHeight(),
        false
    );
    g.setGradientFill(gradient);
    g.fillAll();

    // Draw player ID header
    auto header = bounds.removeFromTop(30);
    g.setColour(juce::Colours::white.withAlpha(0.3f));
    g.fillRect(header);

    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(juce::FontOptions(16.0f, juce::Font::bold)));
    g.drawText("Player " + juce::String(playerId), header, juce::Justification::centred);

    // 🔹 Animated background with enhanced gradient
    juce::Colour baseColor = juce::Colour::fromHSV(
        std::sin(animationTime * 0.08f) * 0.2f + 0.6f,
        0.5f,
        0.7f,
        1.0f
    );

    juce::ColourGradient backgroundGradient(
        baseColor,
        bounds.getTopLeft().toFloat(),
        baseColor.brighter(0.4f),
        bounds.getBottomRight().toFloat(),
        false
    );

    g.setGradientFill(backgroundGradient);
    g.fillRect(bounds);

    // 🔹 Draw ENHANCED animated particles with INTENSE GLOW
    for (int i = 0; i < particles.size(); ++i)
    {
        float pulse = 0.6f + 0.4f * std::sin(animationTime * particleSpeeds[i] * 2.0f);
        float size = particleSizes[i] * pulse;
        float glowIntensity = 0.5f + 0.4f * std::sin(animationTime * 3.0f + i);

        juce::Colour particleColor = particleColors[i];

        // 🔹 Outer glow effect (3 layers)
        for (int glowLayer = 1; glowLayer <= 4; glowLayer++)
        {
            float glowSize = glowLayer * 4.0f;
            float glowAlpha = glowIntensity * (0.4f - glowLayer * 0.08f);

            g.setColour(particleColor.withAlpha(glowAlpha));
            g.fillEllipse(particles[i].x - glowSize, particles[i].y - glowSize,
                size + glowSize * 2, size + glowSize * 2);
        }

        // 🔹 Middle glow
        g.setColour(particleColor.withAlpha(glowIntensity * 0.8f));
        g.fillEllipse(particles[i].x - 8, particles[i].y - 8, size + 16, size + 16);

        // 🔹 Core particle
        g.setColour(particleColor.withAlpha(glowIntensity));
        g.fillEllipse(particles[i].x, particles[i].y, size, size);

        // 🔹 Bright white center
        g.setColour(juce::Colours::white.withAlpha(glowIntensity * 0.9f));
        float centerSize = size * 0.3f;
        g.fillEllipse(particles[i].x + (size - centerSize) * 0.5f,
            particles[i].y + (size - centerSize) * 0.5f,
            centerSize, centerSize);

        // 🔹 Sparkle effect
        if (std::sin(animationTime * 5.0f + i) > 0.8f)
        {
            g.setColour(juce::Colours::white);
            g.fillEllipse(particles[i].x + size * 0.7f, particles[i].y - size * 0.1f,
                size * 0.15f, size * 0.15f);
        }
    }

    // 🔹 Enhanced waves in background
    g.setColour(juce::Colours::white.withAlpha(0.15f));
    for (int i = 0; i < 4; ++i)
    {
        float waveOffset = animationTime * (i + 1) * 0.3f;
        float amplitude = 12.0f * (i + 1);

        juce::Path wavePath;
        wavePath.startNewSubPath(0, bounds.getHeight() / 2 + i * 10);

        for (int x = 0; x < bounds.getWidth(); x += 4)
        {
            float y = bounds.getHeight() / 2 + i * 10 +
                std::sin((x + waveOffset) * 0.015f) * amplitude *
                std::sin(animationTime * 0.3f + i);
            wavePath.lineTo((float)x, y);
        }

        g.strokePath(wavePath, juce::PathStrokeType(1.8f));
    }

    // 🔹 Transparent layer to make UI more visible
    g.setColour(juce::Colours::black.withAlpha(0.3f));
    g.fillRect(bounds);

    // 🔹 Enhanced frame around the interface
    g.setGradientFill(juce::ColourGradient(
        juce::Colours::cyan.withAlpha(0.4f),
        { 0, 0 },
        juce::Colours::orange.withAlpha(0.4f),
        { (float)getWidth(), (float)getHeight() },
        false
    ));
    g.drawRect(bounds, 3);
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
    restartBtn.setBounds(290, y, buttonWidth, height);
    startBtn.setBounds(380, y, 60, height);
    endBtn.setBounds(450, y, 60, height);
    mute.setBounds(520, y, 60, height);
    loop.setBounds(590, y, 60, height);
    backwardBtn.setBounds(660, y, 60, height);
    forwardBtn.setBounds(730, y, 60, height);

    // A-B Loop Controls
    int loopY = y + height + 10;
    setAButton.setBounds(20, loopY, 80, 30);
    setBButton.setBounds(110, loopY, 80, 30);
    clearLoopButton.setBounds(200, loopY, 100, 30);
    segmentLoopToggle.setBounds(310, loopY, 100, 30);

    // Marker Controls
    int markerY = loopY + 40;
    addMarkerButton.setBounds(20, markerY, 100, 30);
    clearMarkersButton.setBounds(130, markerY, 100, 30);
    markersComboBox.setBounds(240, markerY, 200, 30);

    // Session Controls
    int sessionY = markerY + 40;
    saveSessionButton.setBounds(20, sessionY, 100, 30);
    loadSessionButton.setBounds(130, sessionY, 100, 30);

    // Position Slider
    int posY = sessionY + 40;
    positionSlider.setBounds(20, posY, getWidth() - 150, 30);
    positionLabel.setBounds(getWidth() - 120, posY, 100, 30);

    // 🔹 SMALL SLIDERS في المنتصف
    int controlsCenterY = posY + 60;

    // 🔹 إعدادات Sliders صغيرة
    int smallSliderWidth = (getWidth() - 120) / 3; // ثلث العرض
    int smallSliderHeight = 10; // 🔹 صغيرة جداً
    int centerX = getWidth() / 2 - smallSliderWidth / 2;

    // Volume Control - في المنتصف
    int volumeY = controlsCenterY;
    juce::Label* volumeLabel = new juce::Label("volumeLabel", "VOLUME");
    volumeLabel->setColour(juce::Label::textColourId, juce::Colours::white);
    volumeLabel->setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    volumeLabel->setJustificationType(juce::Justification::centred);
    volumeLabel->setBounds(centerX, volumeY, smallSliderWidth, 15);
    addAndMakeVisible(volumeLabel);

    volumeSlider.setBounds(centerX, volumeY + 15, smallSliderWidth, smallSliderHeight);

    // Speed Control - تحت Volume
    int speedY = volumeY + 35;
    juce::Label* speedLabel = new juce::Label("speedLabel", "SPEED");
    speedLabel->setColour(juce::Label::textColourId, juce::Colours::white);
    speedLabel->setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    speedLabel->setJustificationType(juce::Justification::centred);
    speedLabel->setBounds(centerX, speedY, smallSliderWidth, 15);
    addAndMakeVisible(speedLabel);

    speedSlider.setBounds(centerX, speedY + 15, smallSliderWidth, smallSliderHeight);

    // Labels
    int labelsY = speedY + 35;
    titleLabel.setBounds(20, labelsY, getWidth() - 40, 20);
    artistLabel.setBounds(20, labelsY + 25, getWidth() - 40, 20);
    durationLabel.setBounds(20, labelsY + 50, getWidth() - 40, 20);

    // 🔹 Waveform صغيرة في الأسفل
    int waveHeight = 80; // أصغر
    int waveY = getHeight() - waveHeight - 5; // مسافة أقل من الأسفل
    wave.setBounds(20, waveY, getWidth() - 40, waveHeight);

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
        audioPlayer.stop(); // ✅ زر Pause يعمل بشكل صحيح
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

// باقي الدوال تبقى كما هي...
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

    // 🔹 Move particles in beautiful circular patterns
    for (int i = 0; i < particles.size(); ++i)
    {
        float angle = animationTime * particleSpeeds[i] + i * 0.2f;
        float radius = 70.0f + i * 10.0f;

        particles.getReference(i).x = getWidth() / 2 +
            std::cos(angle) * radius * std::sin(animationTime * 0.15f + i * 0.1f);
        particles.getReference(i).y = getHeight() / 2 +
            std::sin(angle) * radius * std::cos(animationTime * 0.15f + i * 0.1f);

        // Reset particles if they go off screen
        if (particles[i].x < -150 || particles[i].x > getWidth() + 150 ||
            particles[i].y < -150 || particles[i].y > getHeight() + 150)
        {
            particles.getReference(i).x = random.nextFloat() * getWidth();
            particles.getReference(i).y = random.nextFloat() * getHeight();
        }
    }

    // 🔹 Repaint for animated background
    repaint();
}

// باقي الدوال (updatePositionDisplay, updateMarkersComboBox, saveSession, loadSession, etc.)
// تبقى كما هي بدون تغيير...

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

    juce::String json;
    json += "{\n";
    json += "  \"currentFile\": \"" + sessionState.currentFile.getFullPathName().replace("\"", "\\\"") + "\",\n";
    json += "  \"currentPosition\": " + juce::String(sessionState.currentPosition) + ",\n";
    json += "  \"volume\": " + juce::String(sessionState.volume) + ",\n";
    json += "  \"speed\": " + juce::String(sessionState.speed) + ",\n";
    json += "  \"isLooping\": " + juce::String(sessionState.isLooping ? "true" : "false") + ",\n";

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

                state.currentFile = juce::File(obj->getProperty("currentFile").toString());
                state.currentPosition = (double)obj->getProperty("currentPosition");
                state.volume = (double)obj->getProperty("volume");
                state.speed = (double)obj->getProperty("speed");
                state.isLooping = (bool)obj->getProperty("isLooping");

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
                            state.markerData.add({ time, name });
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