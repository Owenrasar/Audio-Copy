#include "score_editor_aux.h"
void listScoreWaveformsUI(ApplicationData& app_data) {
    // Retrieve the waveforms from the MusicalScore object
    const auto& forms = app_data.getScore().getWaveforms();

    for(auto iter = forms.begin(); iter != forms.end();iter++ ){
        app_data.getOutputStream() << iter->first << " : " << iter->second->getName() << " " << iter->second->getTypeName() << " " << iter->second->getAmplitude() << "\n";
    }
}

void addScoreWaveformUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Waveform name: ");
    std::string type = app_data.getString("Waveform type: ");
    std::unique_ptr<Waveform> newWaveform = WaveformFactory::create(type, name);
    if (!newWaveform) {
        app_data.getOutputStream() << "Unable to create a waveform of type '" << type << "'.\n";
        return;
    }

    double amp = app_data.getDouble("Amplitude: ");
    newWaveform->setAmplitude(amp);
    Waveforms& forms = app_data.getScore().getWaveforms();
    forms.addWaveform(name,std::move(newWaveform));

}

void editScoreWaveformUI(ApplicationData& app_data) {
    Waveforms& forms = app_data.getScore().getWaveforms();
    std::string findName = app_data.getString("Waveform name: ");
    std::shared_ptr<Waveform> newWaveform = forms.getWaveform(findName);
    if (!newWaveform){
        app_data.getOutputStream() << "Unable to find a waveform with name '"<<findName<<"'.\n";
    } else{
        
    std::ostringstream stream;
        stream.str(""); 
            
        stream << "Amplitude(" << newWaveform->getAmplitude() << "): ";
            
        double amp = app_data.getDouble(stream.str());
        newWaveform->setAmplitude(amp);
    }    
}

int register_score_editor_commands(ApplicationData& app_data) {
    register_menu_test_commands(app_data);
    
    app_data.addAction({"score-add-envelope", addScoreEnvelopeUI, "Add envelope to the score."});
    app_data.addAction({"score-add-waveform", addScoreWaveformUI, "Add waveform to the score."});
    app_data.addAction({"score-edit-envelope", editScoreEnvelopeUI, "Edit envelope in the score."});
    app_data.addAction({"score-edit-waveform", editScoreWaveformUI, "Edit waveform in the score."});
    app_data.addAction({"score-list-envelopes", listScoreEnvelopesUI, "List envelopes in the score."});
    app_data.addAction({"score-list-waveforms", listScoreWaveformsUI , "List waveforms in the score."});
    app_data.addAction({"score-read", readScoreUI, "Read score from file."});

    app_data.addAction({"score-write", writeScoreUI, "Write score to score file."});
    app_data.addAction({"score-list-instruments", listScoreInstrumentsUI, "List instruments in the score."});
    app_data.addAction({"score-add-instrument", addScoreInstrumentUI, "Add instrument to the score."});
    app_data.addAction({"score-edit-instrument", editScoreInstrumentUI, "Edit instrument in the score."});

    app_data.addAction({"score-set-time-signature", setScoreTimeSignatureUI, "Edit the time signature of a score."});
    app_data.addAction({"score-set-tempo", setScoreTempoUI, "Edit the tempo of a score."});

    app_data.addAction({"score-staff-set-instrument", setStaffInstrumentUI, "Change instrument assigned to a staff in the score."});
    app_data.addAction({"score-list-staves", listScoreStavesUI, "List staves in the score."});
    app_data.addAction({"score-add-staff", addStaffUI, "Add a staff to the score."});
    app_data.addAction({"score-show-staff", showStaffUI, "Display staff details."});
    app_data.addAction({"score-staff-add-note", addStaffNoteUI, "Add a note to a staff."});
    app_data.addAction({"score-render", renderScoreUI, "Render score to wav file."});

    
    app_data.addAction({"score-staff-add-note-run", addStaffNoteRunUI, "Add a run of notes to a staff."});
    app_data.addAction({"score-build-all-instruments", 	buildScoreAllPossibleInstrumentsUI, "Build an instrument for each waveform/envelope pair in the score."});
    
    return 0;
}

int score_editor(ApplicationData& app_data) {
    register_score_editor_commands(app_data);
    app_data.mainLoop();
    return 0;
}


void readScoreUI(ApplicationData& app_data) {
    std::string filename = app_data.getString("Filename: ");

    std::ifstream file(filename);
    if (!file) {
        app_data.getOutputStream() << "Error: Could not open file.\n";
        return;
    }

    ScoreReader reader;
    reader.readScore(file, app_data.getScore());
}
void listScoreEnvelopesUI(ApplicationData& app_data) {
    auto& lopes = app_data.getScore().getEnvelopes();
   
    for(auto iter = lopes.begin(); iter != lopes.end();iter++ ){
        app_data.getOutputStream() << iter->first << " : " << iter->second->getName() << " " << iter->second->getTypeName() << " " << iter->second->getMaximumAmplitude() << "\n";
    }
}

void addScoreEnvelopeUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Envelope name: ");
    std::string type = app_data.getString("Envelope type: ");
    
    std::unique_ptr<Envelope> newEnvelope = EnvelopeFactory::create(type, name);
    

    if (!newEnvelope) {
        app_data.getOutputStream() << "Unable to create an envelope of type '" << type << "'.\n";
        return;
    }
    std::shared_ptr<Envelope> envelope = std::move(newEnvelope);
    std::shared_ptr<ADSREnvelope> smolenvelope = nullptr;
    if (type == "ADSR"){
        envelope->setMaximumAmplitude(app_data.getDouble("Maximum amplitude: "));

        smolenvelope = std::dynamic_pointer_cast<ADSREnvelope>(envelope);

        smolenvelope->setAttackSeconds(app_data.getDouble("Attack seconds: "));

        smolenvelope->setDecaySeconds(app_data.getDouble("Decay seconds: "));

        smolenvelope->setSustainAmplitude(app_data.getDouble("Sustain amplitude: "));

        smolenvelope->setReleaseSeconds(app_data.getDouble("Release seconds: "));

    } else if (type == "AD") {
        
        envelope->setMaximumAmplitude(app_data.getDouble("Maximum amplitude: "));

        smolenvelope = std::dynamic_pointer_cast<ADEnvelope>(envelope);
        
        smolenvelope->setAttackSeconds(app_data.getDouble("Attack seconds: "));
    }

    Envelopes& forms = app_data.getScore().getEnvelopes();
    forms.addEnvelope(name,envelope);
}

void editScoreEnvelopeUI(ApplicationData& app_data) {
        Envelopes& forms = app_data.getScore().getEnvelopes();
        std::string findName = app_data.getString("Envelope name: ");
        std::shared_ptr<Envelope> newEnvelope = forms.getEnvelope(findName);
        if (!newEnvelope){
            app_data.getOutputStream() << "Unable to find an envelope with name '"<<findName<<"'.\n";
        } else{
            
        std::ostringstream stream;
        std::string type = newEnvelope->getTypeName();
        
        std::shared_ptr<ADSREnvelope> smolEnvelope = nullptr;
        if (type == "AD") {
            stream.str(""); 
                
            stream << "Maximum amplitude(" << newEnvelope->getMaximumAmplitude() << "): ";
            double amp = app_data.getDouble(stream.str());
            newEnvelope->setMaximumAmplitude(amp);

            smolEnvelope = std::dynamic_pointer_cast<ADEnvelope>(newEnvelope);

            stream.str(""); 
                
            stream << "Attack seconds(" << smolEnvelope->getAttackSeconds() << "): ";
            amp = app_data.getDouble(stream.str());
            smolEnvelope->setAttackSeconds(amp);

        } else {
            stream.str(""); 
                
            stream << "Maximum amplitude(" << newEnvelope->getMaximumAmplitude() << "): ";
            double amp = app_data.getDouble(stream.str());
            newEnvelope->setMaximumAmplitude(amp);


            smolEnvelope = std::dynamic_pointer_cast<ADSREnvelope>(newEnvelope);
            stream.str(""); 
                
            stream << "Attack seconds(" << smolEnvelope->getAttackSeconds() << "): ";
            amp = app_data.getDouble(stream.str());
            smolEnvelope->setAttackSeconds(amp);


            stream.str(""); 
                
            stream << "Decay seconds(" << smolEnvelope->getDecaySeconds() << "): ";
            amp = app_data.getDouble(stream.str());
            smolEnvelope->setDecaySeconds(amp);


            stream.str(""); 
                
            stream << "Sustain amplitude(" << smolEnvelope->getSustainAmplitude() << "): ";
            amp = app_data.getDouble(stream.str());
            smolEnvelope->setSustainAmplitude(amp);

            stream.str(""); 
                
            stream << "Release seconds(" << smolEnvelope->getReleaseSeconds() << "): ";
            amp = app_data.getDouble(stream.str());
            smolEnvelope->setReleaseSeconds(amp);
        }
    }    
}



void writeScoreUI(ApplicationData& app_data) {
    std::string filename = app_data.getString("Filename: ");
    std::ofstream file(filename);
    if (!file) {
        app_data.getOutputStream() << "Error: Could not open file.\n";
        return;
    }

    ScoreWriter writer;
    writer.writeScore(file, app_data.getScore());
}

void listScoreInstrumentsUI(ApplicationData& app_data) {
    
    const auto& instruments = app_data.getScore().getInstrumentarium();

    for (auto iter = instruments.begin(); iter != instruments.end(); ++iter) {
        app_data.getOutputStream() << iter->first << " : " << iter->first << " : " << iter->second->getWaveform()->getName() << " " << iter->second->getEnvelope()->getName() << "\n";
    }
}

void addScoreInstrumentUI(ApplicationData& app_data) {
    std::string ment = app_data.getString("Instrument name: ");
    std::string form = app_data.getString("Waveform name: ");
    std::string lope = app_data.getString("Envelope name: ");

    
               
    Instrumentarium& ments = app_data.getScore().getInstrumentarium();
    Waveforms& forms = app_data.getScore().getWaveforms();
    Envelopes& lopes = app_data.getScore().getEnvelopes();

    auto new_instrument = std::make_shared<Instrument>(ment, forms.getWaveform(form), lopes.getEnvelope(lope));
    ments.addInstrument(ment,std::move(new_instrument));
}

void editScoreInstrumentUI(ApplicationData& app_data) {
    
    Instrumentarium& ments = app_data.getScore().getInstrumentarium();
    
    Waveforms& forms = app_data.getScore().getWaveforms();
    Envelopes& lopes = app_data.getScore().getEnvelopes();

    std::string findName = app_data.getString("Instrument name: ");
    std::shared_ptr<Instrument> new_instrument = ments.getInstrument(findName);
    if (!new_instrument){
        app_data.getOutputStream() << "Unable to find a instrument with name '"<<findName<<"'.\n";
    } else{
        
        std::string formN = app_data.getString("Waveform name: ");
        std::string lopeN = app_data.getString("Envelope name: ");
        std::shared_ptr<Waveform> new_form = forms.getWaveform(formN);
        std::shared_ptr<Envelope> new_lope = lopes.getEnvelope(lopeN);
        new_instrument->setWaveform(new_form);
        new_instrument->setEnvelope(new_lope);
    }  
}

void setScoreTimeSignatureUI(ApplicationData& app_data) {
    int beats, value;
    beats = app_data.getDouble("Beats per bar: ");
    value = app_data.getDouble("Beat value: ");
    app_data.getScore().getTimeSignature().setBeatsPerBar(beats);
    app_data.getScore().getTimeSignature().setBeatValue(value);
}

void setScoreTempoUI(ApplicationData& app_data) {
    double tempo;
    tempo = app_data.getDouble("Beats per minute: ");
    app_data.getScore().setTempo(tempo);
}

void setStaffInstrumentUI(ApplicationData& app_data) {
    std::string staffName = app_data.getString("Staff name: ");
    std::string instrumentName = app_data.getString("Instrument name: ");
    
    MusicalStaff& stave = app_data.getScore().getStaves().getStaff(staffName);
    Instrumentarium& instruments = app_data.getScore().getInstrumentarium();
    
    std::shared_ptr<Instrument> instrument = instruments.getInstrument(instrumentName);
    if (instrument) {
        stave.setInstrument(instrument);
    } else {
        app_data.getOutputStream() << "Error: Instrument '" << instrumentName << "' not found.\n";
    }
}

void listScoreStavesUI(ApplicationData& app_data) //good
{
    
    MusicalStaves& staves = app_data.getScore().getStaves();
    for (const auto& staff : staves) {
        app_data.getOutputStream() << staff.first << " " << staff.second.getInstrument()->getName() << "\n";
    }
}

void addStaffUI(ApplicationData& app_data) {
    std::string staffName = app_data.getString("Staff name: ");
    std::string instrumentName = app_data.getString("Instrument name: ");
    
    Instrumentarium& instruments = app_data.getScore().getInstrumentarium();
    std::shared_ptr<Instrument> instrument = instruments.getInstrument(instrumentName);
    if (!instrument) {
        app_data.getOutputStream() << "Error: Instrument '" << instrumentName << "' not found.\n";
        return;
    }
    
    MusicalStaves& staves = app_data.getScore().getStaves();
    MusicalStaff  staff = MusicalStaff(staffName, instrument);
    staves.addStaff(staffName,staff);
}
void showStaffUI(ApplicationData& app_data) {
    
    std::string staffName = app_data.getString("Staff name: ");
    
    MusicalStaves& staves = app_data.getScore().getStaves();
    MusicalStaff& staff = staves.getStaff(staffName);
    
        app_data.getOutputStream() << staffName << " " << staff.getInstrument()->getName() << "\n";
        
        const auto& notes = staff.getNotes();
        
        for (const auto& note : notes) {
            app_data.getOutputStream() << note.getStart()  << " " <<  note.getNote().getDuration()<< " " << note.getNote().getName() << "\n";
        }
        app_data.getOutputStream() << "\n";
}

void addStaffNoteUI(ApplicationData& app_data) {
    std::string staffName = app_data.getString("Staff name: ");
    double startTime = app_data.getDouble("Start: ");
    std::string duration = app_data.getString("Duration: ");
    std::string pitch = app_data.getString("Note: ");
    
    MusicalStaves& staves = app_data.getScore().getStaves();
    MusicalStaff& staff = staves.getStaff(staffName);
    
    Note note(pitch, duration);
    StaffNote StaffNote(note,startTime);
    staff.addNote(StaffNote);
    
}

void renderScoreUI(ApplicationData& app_data) {
    
    std::string filename = app_data.getString("Filename: ");
    int samplesPerSecond = app_data.getInteger("Samples per second: ");
    int bitsPerSample = app_data.getInteger("Bits per sample: ");

    WavWriter waver = WavWriter();
    //should make a file, should have a WAVfiles that holds the staves  
    // Render score to WAV file
    //app_data.getScore().renderWavChannels(samplesPerSecond, );
    waver.writeWavFromScore(app_data.getScore(),samplesPerSecond,bitsPerSample,filename);
}


void addStaffNoteRunUI(ApplicationData& app_data) {
    /*
    std::string staff_name, first_note_name;
    double start_time, duration;
   staff_name = app_data.getString("Staff name: ");

    start_time = app_data.getDouble("Start: ");;

    duration = app_data.getDouble("Duration: ");

    first_note_name = app_data.getString("First note: ");
    std::cout << "Noting.\n";
    Note first(first_note_name,duration);
    Note second(first.relativeNoteNameFlat(4),duration);
    Note third(first.relativeNoteNameFlat(7),duration);

    MusicalStaff& staff = app_data.getScore().getStaves().getStaff(staff_name);
    staff.addNote(StaffNote(first,start_time));
    staff.addNote(StaffNote(second,start_time+duration));
    staff.addNote(StaffNote(third,start_time+duration+duration));
*/
    std::string staffName = app_data.getString("Staff name: ");
    double startTime = app_data.getDouble("Start: ");
    std::string duration = app_data.getString("Duration: ");
    std::string pitch = app_data.getString("First note: ");
    
    MusicalStaves& staves = app_data.getScore().getStaves();
    MusicalStaff& staff = staves.getStaff(staffName);
    
    Note note1(pitch, duration);
    StaffNote StaffNote1(note1,startTime);
    staff.addNote(StaffNote1);
    
    double dursec = note1.getDuration();

    Note note2(note1.relativeNoteNameFlat(4), duration);
    StaffNote StaffNote2(note2,startTime+dursec);
    staff.addNote(StaffNote2);

    Note note3(note1.relativeNoteNameFlat(7), duration);
    StaffNote StaffNote3(note3,startTime+dursec*2);
    staff.addNote(StaffNote3);

}

void buildScoreInstrumentFromWaveformAndEnvelopePair(ApplicationData& app, std::shared_ptr<Waveform> w, std::shared_ptr<Envelope> e) {
   

    std::string name = w->getName() + "/" + e->getName();

    auto instrument = std::make_shared<Instrument>();
    instrument->setWaveform(w);
    instrument->setEnvelope(e);

    app.getScore().getInstrumentarium().addInstrument(name,instrument);
}

void buildScoreAllPossibleInstrumentsUI(ApplicationData& app) {
    const auto& waveforms = app.getScore().getWaveforms();
    const auto& envelopes = app.getScore().getEnvelopes();

    for (const auto& w_pair : waveforms) {
        for (const auto& e_pair : envelopes) {
            buildScoreInstrumentFromWaveformAndEnvelopePair(app, w_pair.second, e_pair.second);
        }
    }
}