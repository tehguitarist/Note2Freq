#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class Note2FreqEditor : public juce::AudioProcessorEditor,
                        private juce::Timer
{
public:
    explicit Note2FreqEditor (Note2FreqProcessor&);
    ~Note2FreqEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void updateUiFromParameters();
    void updateFrequencyDisplays();
    void setNoteFromButton (int noteIndex);
    void setAccidentalFromButton (int accidental);

    Note2FreqProcessor& processorRef;

    // Note buttons
    juce::TextButton btnC { "C" };
    juce::TextButton btnD { "D" };
    juce::TextButton btnE { "E" };
    juce::TextButton btnF { "F" };
    juce::TextButton btnG { "G" };
    juce::TextButton btnA { "A" };
    juce::TextButton btnB { "B" };
    
    // Accidental buttons
    juce::TextButton btnSharp { "#" };
    juce::TextButton btnFlat { "b" };
    
    // Harmony buttons
    juce::TextButton btnNone { "None" };
    juce::TextButton btnThird { "3rd" };
    juce::TextButton btnFifth { "5th" };
    
    // Major/Minor buttons
    juce::TextButton btnMajor { "Major" };
    juce::TextButton btnMinor { "Minor" };
    
    // Display labels
    juce::Label selectedNoteLabel;
    juce::Label rootFreqLabel;
    juce::Label harmonyNoteLabel;
    juce::Label harmonyFreqLabel;
    
    // Octave labels (0-10)
    juce::Label rootOctaveLabels[11];
    juce::Label rootFreqValues[11];
    juce::Label harmonyOctaveLabels[11];
    juce::Label harmonyFreqValues[11];

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Note2FreqEditor)
};