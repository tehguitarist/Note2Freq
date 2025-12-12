#include "PluginEditor.h"
#include "PluginProcessor.h"

Note2FreqEditor::Note2FreqEditor (Note2FreqProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    // Setup note buttons
    struct NoteBtnInfo { juce::TextButton* btn; int idx; };
    std::vector<NoteBtnInfo> noteButtons {
        { &btnC, 0 }, { &btnD, 1 }, { &btnE, 2 }, { &btnF, 3 },
        { &btnG, 4 }, { &btnA, 5 }, { &btnB, 6 }
    };

    for (auto& nb : noteButtons)
    {
        addAndMakeVisible (*nb.btn);
        nb.btn->setClickingTogglesState (true);
        nb.btn->setColour (juce::TextButton::buttonColourId, juce::Colour (0xff2a2a2a));
        nb.btn->setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xff4a90e2));
        nb.btn->setColour (juce::TextButton::textColourOffId, juce::Colours::lightgrey);
        nb.btn->setColour (juce::TextButton::textColourOnId, juce::Colours::white);
        
        nb.btn->onClick = [this, idx = nb.idx, btn = nb.btn]()
        {
            if (! btn->getToggleState())
            {
                btn->setToggleState (true, juce::dontSendNotification);
                return;
            }
            setNoteFromButton (idx);
        };
    }

    // Setup accidental buttons
    addAndMakeVisible (btnSharp);
    addAndMakeVisible (btnFlat);
    
    for (auto* btn : { &btnSharp, &btnFlat })
    {
        btn->setClickingTogglesState (true);
        btn->setColour (juce::TextButton::buttonColourId, juce::Colour (0xff2a2a2a));
        btn->setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffe2904a));
        btn->setColour (juce::TextButton::textColourOffId, juce::Colours::lightgrey);
        btn->setColour (juce::TextButton::textColourOnId, juce::Colours::white);
    }
    
    btnSharp.onClick = [this]()
    {
        if (! btnSharp.getToggleState())
        {
            setAccidentalFromButton (0);
        }
        else
        {
            setAccidentalFromButton (1);
        }
    };
    
    btnFlat.onClick = [this]()
    {
        if (! btnFlat.getToggleState())
        {
            setAccidentalFromButton (0);
        }
        else
        {
            setAccidentalFromButton (-1);
        }
    };

    // Setup harmony buttons
    struct HarmonyBtnInfo { juce::TextButton* btn; int idx; };
    std::vector<HarmonyBtnInfo> harmonyButtons {
        { &btnNone, 0 }, { &btnThird, 1 }, { &btnFifth, 2 }
    };

    for (auto& hb : harmonyButtons)
    {
        addAndMakeVisible (*hb.btn);
        hb.btn->setClickingTogglesState (true);
        hb.btn->setColour (juce::TextButton::buttonColourId, juce::Colour (0xff2a2a2a));
        hb.btn->setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xff4ae290));
        hb.btn->setColour (juce::TextButton::textColourOffId, juce::Colours::lightgrey);
        hb.btn->setColour (juce::TextButton::textColourOnId, juce::Colours::white);
        
        hb.btn->onClick = [this, idx = hb.idx, btn = hb.btn]()
        {
            if (! btn->getToggleState())
            {
                btn->setToggleState (true, juce::dontSendNotification);
                return;
            }
            
            if (auto* p = dynamic_cast<juce::AudioParameterChoice*> (processorRef.apvts.getParameter ("harmony")))
            {
                int numChoices = p->choices.size();
                float normalized = 0.0f;
                if (numChoices > 1)
                    normalized = (float) idx / (float) (numChoices - 1);
                p->setValueNotifyingHost (normalized);
            }
            updateUiFromParameters();
            updateFrequencyDisplays();
        };
    }

    // Setup major/minor buttons
    addAndMakeVisible (btnMajor);
    addAndMakeVisible (btnMinor);
    
    for (auto* btn : { &btnMajor, &btnMinor })
    {
        btn->setClickingTogglesState (true);
        btn->setColour (juce::TextButton::buttonColourId, juce::Colour (0xff2a2a2a));
        btn->setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffa04ae2));
        btn->setColour (juce::TextButton::textColourOffId, juce::Colours::lightgrey);
        btn->setColour (juce::TextButton::textColourOnId, juce::Colours::white);
    }
    
    btnMajor.onClick = [this]()
    {
        if (! btnMajor.getToggleState())
        {
            btnMajor.setToggleState (true, juce::dontSendNotification);
            return;
        }
        
        if (auto* p = processorRef.apvts.getParameter ("isMajor"))
            p->setValueNotifyingHost (1.0f);
        updateUiFromParameters();
        updateFrequencyDisplays();
    };
    
    btnMinor.onClick = [this]()
    {
        if (! btnMinor.getToggleState())
        {
            btnMinor.setToggleState (true, juce::dontSendNotification);
            return;
        }
        
        if (auto* p = processorRef.apvts.getParameter ("isMajor"))
            p->setValueNotifyingHost (0.0f);
        updateUiFromParameters();
        updateFrequencyDisplays();
    };

    // Setup display labels
    addAndMakeVisible (selectedNoteLabel);
    selectedNoteLabel.setJustificationType (juce::Justification::centred);
    selectedNoteLabel.setFont (juce::FontOptions (28.0f, juce::Font::bold));
    selectedNoteLabel.setColour (juce::Label::textColourId, juce::Colour (0xff4a90e2));
    selectedNoteLabel.setColour (juce::Label::backgroundColourId, juce::Colour (0xff1a1a1a));

    // Setup octave and frequency labels for root note
    for (int i = 0; i < 11; ++i)
    {
        addAndMakeVisible (rootOctaveLabels[i]);
        rootOctaveLabels[i].setJustificationType (juce::Justification::centred);
        rootOctaveLabels[i].setFont (juce::FontOptions (22.0f, juce::Font::bold));
        rootOctaveLabels[i].setColour (juce::Label::textColourId, juce::Colours::lightgrey);
        
        addAndMakeVisible (rootFreqValues[i]);
        rootFreqValues[i].setJustificationType (juce::Justification::centred);
        rootFreqValues[i].setFont (juce::FontOptions (18.0f, juce::Font::plain));
        rootFreqValues[i].setColour (juce::Label::textColourId, juce::Colours::lightgrey);
    }

    // Setup octave and frequency labels for harmony note
    for (int i = 0; i < 11; ++i)
    {
        addAndMakeVisible (harmonyOctaveLabels[i]);
        harmonyOctaveLabels[i].setJustificationType (juce::Justification::centred);
        harmonyOctaveLabels[i].setFont (juce::FontOptions (22.0f, juce::Font::bold));
        harmonyOctaveLabels[i].setColour (juce::Label::textColourId, juce::Colours::lightgrey);
        
        addAndMakeVisible (harmonyFreqValues[i]);
        harmonyFreqValues[i].setJustificationType (juce::Justification::centred);
        harmonyFreqValues[i].setFont (juce::FontOptions (18.0f, juce::Font::plain));
        harmonyFreqValues[i].setColour (juce::Label::textColourId, juce::Colours::lightgrey);
    }

    addAndMakeVisible (harmonyNoteLabel);
    harmonyNoteLabel.setJustificationType (juce::Justification::centred);
    harmonyNoteLabel.setFont (juce::FontOptions (28.0f, juce::Font::bold));
    harmonyNoteLabel.setColour (juce::Label::textColourId, juce::Colour (0xff4ae290));
    harmonyNoteLabel.setColour (juce::Label::backgroundColourId, juce::Colour (0xff1a1a1a));

    setSize (900, 540);

    updateUiFromParameters();
    updateFrequencyDisplays();
    startTimerHz (2);
}

Note2FreqEditor::~Note2FreqEditor()
{
    stopTimer();
}

void Note2FreqEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff1e1e1e));
    
    // Header
    auto headerArea = getLocalBounds().removeFromTop (50);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff2a2a2a), 0, 0,
                                             juce::Colour (0xff1a1a1a), 0, (float) headerArea.getBottom(),
                                             false));
    g.fillRect (headerArea);
    
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (20.0f, juce::Font::bold));
    g.drawText ("Note Frequency Reference", headerArea.reduced (15, 0), juce::Justification::centredLeft);
    
    g.setColour (juce::Colour (0xff3a3a3a));
    g.drawLine (0, 50, (float) getWidth(), 50, 1.0f);
    
    // Section labels
    g.setColour (juce::Colours::lightgrey);
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    g.drawText ("NOTE SELECTION", getWidth() / 2 - 100, 60, 200, 20, juce::Justification::centred);
    g.drawText ("ACCIDENTALS", 125, 150, 200, 20, juce::Justification::centredLeft);
    g.drawText ("HARMONY", 335, 150, 200, 20, juce::Justification::centredLeft);
    g.drawText ("QUALITY", 610, 150, 200, 20, juce::Justification::centredLeft);
    g.drawText ("ROOT NOTE", getWidth() / 2 - 100, 240, 200, 20, juce::Justification::centred);
    
    if (processorRef.getHarmonyType() > 0)
    {
        g.drawText ("HARMONY NOTE", getWidth() / 2 - 100, 380, 200, 20, juce::Justification::centred);
    }
}

void Note2FreqEditor::resized()
{
    auto bounds = getLocalBounds();
    bounds.removeFromTop (50);
    
    auto content = bounds.reduced (15, 10);
    content.removeFromTop (10);
    
    // Note buttons row - centred and wider
    content.removeFromTop (20);
    auto noteRow = content.removeFromTop (40);
    int spacing = 8;
    int totalBtnWidth = 500;
    int btnW = (totalBtnWidth - spacing * 6) / 7;
    int startX = (getWidth() - totalBtnWidth) / 2;
    int x = startX;
    
    for (auto* btn : { &btnC, &btnD, &btnE, &btnF, &btnG, &btnA, &btnB })
    {
        btn->setBounds (x, noteRow.getY(), btnW, noteRow.getHeight());
        x += btnW + spacing;
    }
    
    content.removeFromTop (20);
    
    // Accidentals and harmony row - centred
    content.removeFromTop (30);
    auto controlRow = content.removeFromTop (40);
    
    // Calculate total width needed for all controls
    int totalControlWidth = 80 + 10 + 80 + 40 + 80 + 10 + 80 + 10 + 80 + 20 + 80 + 10 + 80;
    int controlStartX = (getWidth() - totalControlWidth) / 2;
    
    auto centredControlRow = juce::Rectangle<int> (controlStartX, controlRow.getY(), totalControlWidth, controlRow.getHeight());
    
    btnSharp.setBounds (centredControlRow.removeFromLeft (80));
    centredControlRow.removeFromLeft (10);
    btnFlat.setBounds (centredControlRow.removeFromLeft (80));
    
    centredControlRow.removeFromLeft (40);
    
    btnNone.setBounds (centredControlRow.removeFromLeft (80));
    centredControlRow.removeFromLeft (10);
    btnThird.setBounds (centredControlRow.removeFromLeft (80));
    centredControlRow.removeFromLeft (10);
    btnFifth.setBounds (centredControlRow.removeFromLeft (80));
    
    centredControlRow.removeFromLeft (20);
    
    btnMajor.setBounds (centredControlRow.removeFromLeft (80));
    centredControlRow.removeFromLeft (10);
    btnMinor.setBounds (centredControlRow.removeFromLeft (80));
    
    content.removeFromTop (15);
    
    // Display areas
    content.removeFromTop (30);
    
    // Root note section
    selectedNoteLabel.setBounds (content.removeFromTop (40));
    content.removeFromTop (5);
    
    // Grid layout for octaves and frequencies (single row)
    auto rootGridArea = content.removeFromTop (70);
    int gridWidth = getWidth() - 30;
    int cellWidth = gridWidth / 11;
    
    // First row: octave labels
    for (int i = 0; i < 11; ++i)
    {
        rootOctaveLabels[i].setBounds (15 + (i * cellWidth), rootGridArea.getY(), cellWidth, 30);
    }
    
    // Second row: all frequency values in one row
    for (int i = 0; i < 11; ++i)
    {
        rootFreqValues[i].setBounds (15 + (i * cellWidth), rootGridArea.getY() + 35, cellWidth, 30);
    }
    
    bool showHarmony = processorRef.getHarmonyType() > 0;
    
    if (showHarmony)
    {
        content.removeFromTop (20);
        harmonyNoteLabel.setBounds (content.removeFromTop (40));
        content.removeFromTop (5);
        
        auto harmGridArea = content.removeFromTop (70);
        
        // First row: octave labels
        for (int i = 0; i < 11; ++i)
        {
            harmonyOctaveLabels[i].setBounds (15 + (i * cellWidth), harmGridArea.getY(), cellWidth, 30);
        }
        
        // Second row: all frequency values in one row
        for (int i = 0; i < 11; ++i)
        {
            harmonyFreqValues[i].setBounds (15 + (i * cellWidth), harmGridArea.getY() + 35, cellWidth, 30);
        }
        
        // Make harmony labels visible
        for (int i = 0; i < 11; ++i)
        {
            harmonyOctaveLabels[i].setVisible (true);
            harmonyFreqValues[i].setVisible (true);
        }
    }
    else
    {
        harmonyNoteLabel.setBounds (0, 0, 0, 0);
        
        // Hide harmony labels
        for (int i = 0; i < 11; ++i)
        {
            harmonyOctaveLabels[i].setVisible (false);
            harmonyFreqValues[i].setVisible (false);
        }
    }
}

void Note2FreqEditor::timerCallback()
{
    updateUiFromParameters();
}

void Note2FreqEditor::setNoteFromButton (int noteIndex)
{
    if (auto* p = dynamic_cast<juce::AudioParameterChoice*> (processorRef.apvts.getParameter ("note")))
    {
        int numChoices = p->choices.size();
        float normalized = 0.0f;
        if (numChoices > 1)
            normalized = (float) noteIndex / (float) (numChoices - 1);
        p->setValueNotifyingHost (normalized);
    }
    updateUiFromParameters();
    updateFrequencyDisplays();
}

void Note2FreqEditor::setAccidentalFromButton (int accidental)
{
    if (auto* p = dynamic_cast<juce::AudioParameterChoice*> (processorRef.apvts.getParameter ("accidental")))
    {
        int choiceIdx = (accidental == 1) ? 1 : (accidental == -1) ? 2 : 0;
        int numChoices = p->choices.size();
        float normalized = 0.0f;
        if (numChoices > 1)
            normalized = (float) choiceIdx / (float) (numChoices - 1);
        p->setValueNotifyingHost (normalized);
    }
    updateUiFromParameters();
    updateFrequencyDisplays();
}

void Note2FreqEditor::updateUiFromParameters()
{
    int note = processorRef.getSelectedNote();
    int acc = processorRef.getAccidental();
    int harmony = processorRef.getHarmonyType();
    bool isMajor = processorRef.getIsMajor();
    
    // Update note buttons
    btnC.setToggleState (note == 0, juce::dontSendNotification);
    btnD.setToggleState (note == 1, juce::dontSendNotification);
    btnE.setToggleState (note == 2, juce::dontSendNotification);
    btnF.setToggleState (note == 3, juce::dontSendNotification);
    btnG.setToggleState (note == 4, juce::dontSendNotification);
    btnA.setToggleState (note == 5, juce::dontSendNotification);
    btnB.setToggleState (note == 6, juce::dontSendNotification);
    
    // Update accidental buttons
    btnSharp.setToggleState (acc == 1, juce::dontSendNotification);
    btnFlat.setToggleState (acc == -1, juce::dontSendNotification);
    
    // Update harmony buttons
    btnNone.setToggleState (harmony == 0, juce::dontSendNotification);
    btnThird.setToggleState (harmony == 1, juce::dontSendNotification);
    btnFifth.setToggleState (harmony == 2, juce::dontSendNotification);
    
    // Update major/minor buttons
    btnMajor.setToggleState (isMajor, juce::dontSendNotification);
    btnMinor.setToggleState (! isMajor, juce::dontSendNotification);
    
    // Enable/disable major/minor for fifth (perfect 5th is same for both)
    bool enableMajMin = (harmony == 1); // Only for thirds
    btnMajor.setEnabled (enableMajMin);
    btnMinor.setEnabled (enableMajMin);
    
    // Trigger layout update if harmony visibility changed
    static int prevHarmony = -1;
    if (prevHarmony != harmony)
    {
        prevHarmony = harmony;
        resized();
        repaint();
    }
}

void Note2FreqEditor::updateFrequencyDisplays()
{
    int note = processorRef.getSelectedNote();
    int acc = processorRef.getAccidental();
    juce::String noteName = processorRef.getSelectedNoteName();
    
    selectedNoteLabel.setText (noteName, juce::dontSendNotification);
    
    // Update root note octave labels and frequencies
    for (int octave = 0; octave <= 10; ++octave)
    {
        double freq = processorRef.getFrequencyForNote (note, acc, octave);
        
        rootOctaveLabels[octave].setText (juce::String (octave), juce::dontSendNotification);
        rootFreqValues[octave].setText (juce::String (freq, 2), juce::dontSendNotification);
    }
    
    // Update harmony note if applicable
    int harmonyType = processorRef.getHarmonyType();
    if (harmonyType > 0)
    {
        juce::String harmonyName = processorRef.getHarmonyNoteName();
        harmonyNoteLabel.setText (harmonyName, juce::dontSendNotification);
        
        // Parse harmony note to get its base note and accidental
        const char* noteNames[] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
        int chromaticNote = -1;
        for (int i = 0; i < 12; ++i)
        {
            if (harmonyName == noteNames[i])
            {
                chromaticNote = i;
                break;
            }
        }
        
        if (chromaticNote >= 0)
        {
            // Map chromatic back to natural note + accidental
            const int chromaticToNatural[] = { 0, 0, 1, 1, 2, 3, 3, 4, 4, 5, 5, 6 };
            const int chromaticToAcc[] = { 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0 };
            
            int harmonyNote = chromaticToNatural[chromaticNote];
            int harmonyAcc = chromaticToAcc[chromaticNote];
            
            for (int octave = 0; octave <= 10; ++octave)
            {
                double freq = processorRef.getFrequencyForNote (harmonyNote, harmonyAcc, octave);
                
                harmonyOctaveLabels[octave].setText (juce::String (octave), juce::dontSendNotification);
                harmonyFreqValues[octave].setText (juce::String (freq, 2), juce::dontSendNotification);
            }
        }
    }
    else
    {
        harmonyNoteLabel.setText ("", juce::dontSendNotification);
    }
}