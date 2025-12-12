#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

juce::AudioProcessorValueTreeState::ParameterLayout Note2FreqProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // Note selection: C=0, D=1, E=2, F=3, G=4, A=5, B=6
    juce::StringArray noteChoices { "C", "D", "E", "F", "G", "A", "B" };
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        "note", "Note", noteChoices, 0));

    // Accidental: Natural=0, Sharp=1, Flat=2
    juce::StringArray accidentalChoices { "Natural", "Sharp", "Flat" };
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        "accidental", "Accidental", accidentalChoices, 0));

    // Harmony: None=0, Third=1, Fifth=2
    juce::StringArray harmonyChoices { "None", "Third", "Fifth" };
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        "harmony", "Harmony", harmonyChoices, 0));

    // Major/Minor
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        "isMajor", "Major", true));

    return { params.begin(), params.end() };
}

Note2FreqProcessor::Note2FreqProcessor()
    : AudioProcessor (BusesProperties()
#if ! JucePlugin_IsMidiEffect
 #if ! JucePlugin_IsSynth
                     .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
 #endif
                     .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
#endif
                     ),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    apvts.addParameterListener ("note", this);
    apvts.addParameterListener ("accidental", this);
    apvts.addParameterListener ("harmony", this);
    apvts.addParameterListener ("isMajor", this);
}

Note2FreqProcessor::~Note2FreqProcessor()
{
    apvts.removeParameterListener ("note", this);
    apvts.removeParameterListener ("accidental", this);
    apvts.removeParameterListener ("harmony", this);
    apvts.removeParameterListener ("isMajor", this);
}

void Note2FreqProcessor::prepareToPlay (double /*sampleRate*/, int /*samplesPerBlock*/)
{
}

void Note2FreqProcessor::releaseResources()
{
}

void Note2FreqProcessor::parameterChanged (const juce::String& /*paramID*/, float /*newValue*/)
{
}

int Note2FreqProcessor::getSelectedNote() const
{
    if (auto* p = dynamic_cast<juce::AudioParameterChoice*> (apvts.getParameter ("note")))
        return p->getIndex();
    return 0;
}

int Note2FreqProcessor::getAccidental() const
{
    if (auto* p = dynamic_cast<juce::AudioParameterChoice*> (apvts.getParameter ("accidental")))
    {
        int idx = p->getIndex();
        if (idx == 1) return 1;  // sharp
        if (idx == 2) return -1; // flat
    }
    return 0; // natural
}

int Note2FreqProcessor::getHarmonyType() const
{
    if (auto* p = dynamic_cast<juce::AudioParameterChoice*> (apvts.getParameter ("harmony")))
        return p->getIndex();
    return 0;
}

bool Note2FreqProcessor::getIsMajor() const
{
    if (auto* pb = dynamic_cast<juce::AudioParameterBool*> (apvts.getParameter ("isMajor")))
        return pb->get();
    return true;
}

juce::String Note2FreqProcessor::getSelectedNoteName() const
{
    const char* noteNames[] = { "C", "D", "E", "F", "G", "A", "B" };
    int note = getSelectedNote();
    int acc = getAccidental();
    
    juce::String name = noteNames[note];
    if (acc == 1) name += "#";
    else if (acc == -1) name += "b";
    
    return name;
}

int Note2FreqProcessor::getHarmonyNoteOffset() const
{
    int harmonyType = getHarmonyType();
    if (harmonyType == 0) return 0; // none
    
    bool isMajor = getIsMajor();
    
    if (harmonyType == 1) // third
        return isMajor ? 4 : 3; // major 3rd = 4 semitones, minor 3rd = 3 semitones
    
    if (harmonyType == 2) // fifth
        return 7; // perfect 5th = 7 semitones (same for major and minor)
    
    return 0;
}

juce::String Note2FreqProcessor::getHarmonyNoteName() const
{
    int harmonyType = getHarmonyType();
    if (harmonyType == 0) return "";
    
    const char* noteNames[] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
    
    // Convert selected note to chromatic scale
    int note = getSelectedNote();
    int acc = getAccidental();
    
    // Map natural notes to chromatic: C=0, D=2, E=4, F=5, G=7, A=9, B=11
    const int naturalToChromatic[] = { 0, 2, 4, 5, 7, 9, 11 };
    int chromatic = naturalToChromatic[note] + acc;
    
    // Add harmony offset
    chromatic = (chromatic + getHarmonyNoteOffset()) % 12;
    
    return noteNames[chromatic];
}

double Note2FreqProcessor::getFrequencyForNote (int note, int accidental, int octave) const
{
    // A4 = 440 Hz, MIDI note 69
    // Map natural notes to chromatic: C=0, D=2, E=4, F=5, G=7, A=9, B=11
    const int naturalToChromatic[] = { 0, 2, 4, 5, 7, 9, 11 };
    
    int chromatic = naturalToChromatic[note] + accidental;
    int midiNote = chromatic + (octave * 12) + 12; // +12 because C0 starts at MIDI note 12
    
    // Calculate frequency: f = 440 * 2^((n-69)/12)
    return 440.0 * std::pow (2.0, (midiNote - 69) / 12.0);
}

bool Note2FreqProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
#if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
#else
    const auto& outLayout = layouts.getMainOutputChannelSet();
    const auto& inLayout  = layouts.getMainInputChannelSet();

    if (inLayout == outLayout && ! outLayout.isDisabled())
        return true;

    return false;
#endif
}

void Note2FreqProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void Note2FreqProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));

    if (xmlState != nullptr)
        if (xmlState->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

void Note2FreqProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& /*midiMessages*/)
{
    juce::ScopedNoDenormals noDenormals;

    const int numInput = getTotalNumInputChannels();
    const int numOutput = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    // Clear unused output channels
    for (int ch = numInput; ch < numOutput; ++ch)
        buffer.clear (ch, 0, numSamples);

    // Pass through audio
    for (int ch = 0; ch < juce::jmin (numInput, numOutput); ++ch)
    {
        float* out = buffer.getWritePointer (ch);
        const float* in = buffer.getReadPointer (ch);
        if (out != in)
            std::memmove (out, in, (size_t) numSamples * sizeof (float));
    }
}

juce::AudioProcessorEditor* Note2FreqProcessor::createEditor()
{
    return new Note2FreqEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new Note2FreqProcessor();
}