#include "Wave.h"

Wave::Wave(PlayerAudio& audio)
    : audioPlayer(audio), thumbnail(audio.getAudioThumbnail())
{
    thumbnail.addChangeListener(this);
    startTimerHz(30);
}

Wave::~Wave()
{
    thumbnail.removeChangeListener(this);
}

void Wave::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);
    g.setColour(juce::Colours::greenyellow);
    thumbnail.drawChannels(g, getLocalBounds(), 0.0, thumbnail.getTotalLength(), 1.0f);
    
    drawLoopSegment(g);
    drawMarkers(g);
    drawPlayhead(g);
}

void Wave::drawPlayhead(juce::Graphics& g)
{
    auto duration = (float)audioPlayer.getLengthInSeconds();
    if (duration > 0.0f)
    {
        auto currentPos = (float)audioPlayer.getCurrentPosition();
        auto playheadX = (currentPos / duration) * (float)getWidth();
        g.setColour(juce::Colours::red);
        g.drawRect((int)playheadX, 0, 2, getHeight());
    }
}

void Wave::drawLoopSegment(juce::Graphics& g)
{
    if (audioPlayer.isSegmentLooping())
    {
        auto duration = (float)audioPlayer.getLengthInSeconds();
        if (duration > 0.0f)
        {
            auto loopStartX = (float)(audioPlayer.getLoopStart() / duration) * (float)getWidth();
            auto loopEndX = (float)(audioPlayer.getLoopEnd() / duration) * (float)getWidth();
            
            // 🔹 LIGHTER BLUE for loop segment
            g.setColour(juce::Colours::lightblue.withAlpha(0.3f));
            
            g.fillRect((int)loopStartX, 0, (int)(loopEndX - loopStartX), getHeight());
            
            // 🔹 LIGHTER CYAN for loop boundaries
            g.setColour(juce::Colours::lightcyan);
            g.drawRect((int)loopStartX, 0, 2, getHeight(), 2);
            g.drawRect((int)loopEndX, 0, 2, getHeight(), 2);
        }
    }
}

void Wave::drawMarkers(juce::Graphics& g)
{
    auto duration = (float)audioPlayer.getLengthInSeconds();
    if (duration > 0.0f)
    {
        const auto& markers = audioPlayer.getMarkers();
        for (int i = 0; i < markers.size(); ++i)
        {
            const auto& marker = markers[i];
            auto markerX = (float)(marker.time / duration) * (float)getWidth();
            
            g.setColour(marker.color);
            g.drawRect((int)markerX, 0, 2, getHeight(), 2);
            
            // Draw marker label
            g.setColour(juce::Colours::white);
            g.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::plain)));
            g.drawText(marker.name, 
                       (int)markerX + 5, 5, 100, 12,
                       juce::Justification::left);
        }
    }
}

void Wave::mouseDown(const juce::MouseEvent& event)
{
    if (event.mods.isRightButtonDown())
    {
        double clickTime = getTimeForXPosition(event.x);
        
        if (event.mods.isShiftDown())
        {
            audioPlayer.setLoopStart(clickTime);
        }
        else if (event.mods.isCtrlDown())
        {
            audioPlayer.setLoopEnd(clickTime);
        }
        repaint();
    }
    else
    {
        double clickTime = getTimeForXPosition(event.x);
        audioPlayer.setPosition(clickTime);
    }
}

void Wave::mouseDrag(const juce::MouseEvent& event)
{
    if (!event.mods.isRightButtonDown())
    {
        double dragTime = getTimeForXPosition(event.x);
        audioPlayer.setPosition(dragTime);
    }
}

double Wave::getTimeForXPosition(int x) const
{
    auto duration = audioPlayer.getLengthInSeconds();
    auto pos = juce::jlimit(0.0, duration, (x / (double)getWidth()) * duration);
    return pos;
}

void Wave::changeListenerCallback(juce::ChangeBroadcaster* source)
{
    if (source == &thumbnail)
        repaint();
}

void Wave::timerCallback()
{
    if (audioPlayer.isPlaying())
        repaint();
}
