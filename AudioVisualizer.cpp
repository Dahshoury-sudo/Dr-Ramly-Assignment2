#include "AudioVisualizer.h"

AudioVisualizer::AudioVisualizer(PlayerAudio& player1, PlayerAudio& player2)
    : audioPlayer1(player1), audioPlayer2(player2)
{
    audioData1.resize(512);
    audioData2.resize(512);
    spectrumData1.resize(256);
    spectrumData2.resize(256);
    
    // Title
    titleLabel.setText("Audio Visualizer", juce::dontSendNotification);
    titleLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    titleLabel.setFont(juce::Font(juce::FontOptions(20.0f, juce::Font::bold)));
    addAndMakeVisible(titleLabel);
    
    // Visualization mode buttons
    waveformButton.setButtonText("Waveform");
    spectrumButton.setButtonText("Spectrum");
    circularButton.setButtonText("Circular");
    
    waveformButton.addListener(this);
    spectrumButton.addListener(this);
    circularButton.addListener(this);
    
    waveformButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkblue);
    spectrumButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkred);
    circularButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkgreen);
    
    addAndMakeVisible(waveformButton);
    addAndMakeVisible(spectrumButton);
    addAndMakeVisible(circularButton);
    
    startTimerHz(30);
}

AudioVisualizer::~AudioVisualizer()
{
}

void AudioVisualizer::paint(juce::Graphics& g)
{
    // Professional dark background
    g.fillAll(juce::Colour::fromRGB(20, 22, 30));
    
    // Draw visualization area
    auto vizArea = getLocalBounds().reduced(10);
    vizArea.removeFromTop(40); // Title area
    vizArea.removeFromTop(40); // Buttons area
    
    g.setColour(juce::Colours::white.withAlpha(0.1f));
    g.fillRoundedRectangle(vizArea.toFloat(), 8.0f);
    
    g.saveState();
    g.reduceClipRegion(vizArea);
    
    switch (visualizerType)
    {
        case 0: drawWaveform(g); break;
        case 1: drawSpectrum(g); break;
        case 2: drawCircularVisualizer(g); break;
        case 3: drawOscilloscope(g); break;
    }
    
    g.restoreState();
    
    // Draw border around visualization area
    g.setColour(juce::Colours::white.withAlpha(0.3f));
    g.drawRoundedRectangle(vizArea.toFloat(), 8.0f, 2.0f);
}

void AudioVisualizer::resized()
{
    auto area = getLocalBounds().reduced(10);
    
    titleLabel.setBounds(area.removeFromTop(30));
    area.removeFromTop(10);
    
    auto buttonArea = area.removeFromTop(30);
    int buttonWidth = buttonArea.getWidth() / 3;
    waveformButton.setBounds(buttonArea.removeFromLeft(buttonWidth).reduced(2));
    spectrumButton.setBounds(buttonArea.removeFromLeft(buttonWidth).reduced(2));
    circularButton.setBounds(buttonArea.reduced(2));
}

void AudioVisualizer::timerCallback()
{
    updateAudioData();
    repaint();
}

void AudioVisualizer::buttonClicked(juce::Button* button)
{
    if (button == &waveformButton)
        visualizerType = 0;
    else if (button == &spectrumButton)
        visualizerType = 1;
    else if (button == &circularButton)
        visualizerType = 2;
    
    repaint();
}

void AudioVisualizer::updateAudioData()
{
    // Simulate audio data update
    auto time = juce::Time::getMillisecondCounter() * 0.001f;
    
    for (int i = 0; i < audioData1.size(); ++i)
    {
        float t = (float)i / audioData1.size();
        audioData1.set(i, 0.6f * std::sin(t * 25.0f + time * 2.0f) * 
                              std::sin(time * 0.5f));
        audioData2.set(i, 0.4f * std::cos(t * 20.0f + time * 1.8f) * 
                              std::cos(time * 0.3f));
    }
    
    // Generate spectrum data
    for (int i = 0; i < spectrumData1.size(); ++i)
    {
        float freq = (float)i / spectrumData1.size();
        spectrumData1.set(i, 0.7f * std::sin(freq * 30.0f + time) * 
                                 (1.0f - freq) + 0.1f * std::sin(time * 3.0f));
        spectrumData2.set(i, 0.5f * std::cos(freq * 25.0f + time * 1.2f) * 
                                 (1.0f - freq) + 0.1f * std::cos(time * 2.5f));
    }
}

void AudioVisualizer::drawWaveform(juce::Graphics& g)
{
    auto bounds = getLocalBounds().reduced(20);
    bounds.removeFromTop(80);
    
    // Draw player 1 waveform (green)
    juce::Path path1;
    path1.startNewSubPath(bounds.getX(), bounds.getCentreY());
    
    for (int i = 0; i < audioData1.size(); ++i)
    {
        float x = bounds.getX() + (float)i / audioData1.size() * bounds.getWidth();
        float y = bounds.getCentreY() + audioData1[i] * bounds.getHeight() / 3;
        
        if (i == 0)
            path1.startNewSubPath(x, y);
        else
            path1.lineTo(x, y);
    }
    
    juce::ColourGradient grad1(juce::Colours::lime, 0, bounds.getY(),
                              juce::Colours::green, 0, bounds.getBottom(),
                              false);
    g.setGradientFill(grad1);
    g.strokePath(path1, juce::PathStrokeType(3.0f));
    
    // Draw player 2 waveform (blue)
    juce::Path path2;
    path2.startNewSubPath(bounds.getX(), bounds.getCentreY());
    
    for (int i = 0; i < audioData2.size(); ++i)
    {
        float x = bounds.getX() + (float)i / audioData2.size() * bounds.getWidth();
        float y = bounds.getCentreY() + audioData2[i] * bounds.getHeight() / 3;
        
        if (i == 0)
            path2.startNewSubPath(x, y);
        else
            path2.lineTo(x, y);
    }
    
    juce::ColourGradient grad2(juce::Colours::cyan, 0, bounds.getY(),
                              juce::Colours::blue, 0, bounds.getBottom(),
                              false);
    g.setGradientFill(grad2);
    g.strokePath(path2, juce::PathStrokeType(2.0f));
}

void AudioVisualizer::drawSpectrum(juce::Graphics& g)
{
    auto bounds = getLocalBounds().reduced(20);
    bounds.removeFromTop(80);
    
    float barWidth = bounds.getWidth() / spectrumData1.size();
    
    for (int i = 0; i < spectrumData1.size(); ++i)
    {
        float height1 = spectrumData1[i] * bounds.getHeight();
        float height2 = spectrumData2[i] * bounds.getHeight();
        
        // Player 1 spectrum (left side, green)
        auto bar1 = juce::Rectangle<float>(bounds.getX() + i * barWidth, 
                                         bounds.getBottom() - height1,
                                         barWidth - 1, height1);
        
        juce::ColourGradient grad1(juce::Colours::lime, bar1.getTopLeft(),
                                  juce::Colours::green, bar1.getBottomLeft(),
                                  false);
        g.setGradientFill(grad1);
        g.fillRect(bar1);
        
        // Player 2 spectrum (right side, blue)
        auto bar2 = juce::Rectangle<float>(bounds.getX() + i * barWidth, 
                                         bounds.getBottom() - height2,
                                         barWidth - 1, height2);
        
        juce::ColourGradient grad2(juce::Colours::cyan, bar2.getTopLeft(),
                                  juce::Colours::blue, bar2.getBottomLeft(),
                                  false);
        g.setGradientFill(grad2);
        g.fillRect(bar2);
    }
}

void AudioVisualizer::drawCircularVisualizer(juce::Graphics& g)
{
    auto bounds = getLocalBounds().reduced(20);
    bounds.removeFromTop(80);
    
    auto center = bounds.getCentre();
    float radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.4f;
    
    // Draw circular waveform for player 1 (outer)
    juce::Path circlePath1;
    for (int i = 0; i < audioData1.size(); ++i)
    {
        float angle = (float)i / audioData1.size() * juce::MathConstants<float>::twoPi;
        float waveRadius = radius + audioData1[i] * radius * 0.5f;
        
        juce::Point<float> point(center.x + std::cos(angle) * waveRadius,
                                center.y + std::sin(angle) * waveRadius);
        
        if (i == 0)
            circlePath1.startNewSubPath(point);
        else
            circlePath1.lineTo(point);
    }
    circlePath1.closeSubPath();
    
    juce::ColourGradient grad1(juce::Colours::lime, center.x, center.y - radius,
                              juce::Colours::green, center.x, center.y + radius,
                              false);
    g.setGradientFill(grad1);
    g.strokePath(circlePath1, juce::PathStrokeType(3.0f));
    
    // Draw circular waveform for player 2 (inner)
    juce::Path circlePath2;
    for (int i = 0; i < audioData2.size(); ++i)
    {
        float angle = (float)i / audioData2.size() * juce::MathConstants<float>::twoPi;
        float waveRadius = radius * 0.6f + audioData2[i] * radius * 0.3f;
        
        juce::Point<float> point(center.x + std::cos(angle) * waveRadius,
                                center.y + std::sin(angle) * waveRadius);
        
        if (i == 0)
            circlePath2.startNewSubPath(point);
        else
            circlePath2.lineTo(point);
    }
    circlePath2.closeSubPath();
    
    juce::ColourGradient grad2(juce::Colours::cyan, center.x, center.y - radius * 0.6f,
                              juce::Colours::blue, center.x, center.y + radius * 0.6f,
                              false);
    g.setGradientFill(grad2);
    g.strokePath(circlePath2, juce::PathStrokeType(2.0f));
}

void AudioVisualizer::drawOscilloscope(juce::Graphics& g)
{
    auto bounds = getLocalBounds().reduced(20);
    bounds.removeFromTop(80);
    
    // Draw oscilloscope-style visualization
    juce::Path scopePath1;
    juce::Path scopePath2;
    
    for (int i = 0; i < audioData1.size(); ++i)
    {
        float x = bounds.getX() + (float)i / audioData1.size() * bounds.getWidth();
        float y1 = bounds.getCentreY() + audioData1[i] * bounds.getHeight() / 2;
        float y2 = bounds.getCentreY() + audioData2[i] * bounds.getHeight() / 2;
        
        if (i == 0)
        {
            scopePath1.startNewSubPath(x, y1);
            scopePath2.startNewSubPath(x, y2);
        }
        else
        {
            scopePath1.lineTo(x, y1);
            scopePath2.lineTo(x, y2);
        }
    }
    
    g.setColour(juce::Colours::lime.withAlpha(0.8f));
    g.strokePath(scopePath1, juce::PathStrokeType(2.0f));
    
    g.setColour(juce::Colours::cyan.withAlpha(0.8f));
    g.strokePath(scopePath2, juce::PathStrokeType(2.0f));
}