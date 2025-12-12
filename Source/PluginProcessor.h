#pragma once
#include <JuceHeader.h>

class Note2FreqProcessor : public juce::AudioProcessor,
                           private juce::AudioProcessorValueTreeState::Listener
{
public:
    Note2FreqProcessor();
    ~Note2FreqProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Note2Freq"; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int /*index*/) override {}
    const juce::String getProgramName (int /*index*/) override { return {}; }
    void changeProgramName (int /*index*/, const juce::String& /*newName*/) override {}

    double getTailLengthSeconds() const override { return 0.0; }

    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    // Public interface for editor
    int getSelectedNote() const; // 0=C, 1=D, 2=E, 3=F, 4=G, 5=A, 6=B
    int getAccidental() const; // 0=natural, 1=sharp, -1=flat
    int getHarmonyType() const; // 0=none, 1=third, 2=fifth
    bool getIsMajor() const;
    juce::String getSelectedNoteName() const;
    juce::String getHarmonyNoteName() const;
    double getFrequencyForNote (int note, int accidental, int octave) const;

    juce::AudioProcessorValueTreeState apvts;

private:
    void parameterChanged (const juce::String& paramID, float newValue) override;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    int getHarmonyNoteOffset() const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Note2FreqProcessor)
};
