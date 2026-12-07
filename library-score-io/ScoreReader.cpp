#include "ScoreReader.h"
#include "WaveformFactory.h"
#include "EnvelopeFactory.h"
#include <iostream>
#include <string>

ScoreReader::ScoreReader() {}

ScoreReader::~ScoreReader() {}

void ScoreReader::readScore(std::istream& input_stream, MusicalScore& score) const {
    std::string keyword;
    input_stream >> keyword;

    if (keyword != "SCORE") {
        return; // Fail if the input doesn't start with SCORE
    }

    while (input_stream >> keyword) {
        if (keyword == "SCORE-END") {
            return; // Successfully reached the end of the score
        } 
        else if (keyword == "WAVEFORM") {
            readWaveform(input_stream, score);
        } 
        else if (keyword == "ENVELOPE") {
            readEnvelope(input_stream, score);
        }
        else if (keyword == "INSTRUMENT") {
            readInstrument(input_stream, score);
        }else if (keyword == "TIME-SIGNATURE") {
            int beats, value;
            input_stream >> beats >> value;
            score.getTimeSignature().setBeatsPerBar(beats);
            score.getTimeSignature().setBeatValue(value);
        }
        else if (keyword == "TEMPO") {
            double tempo;
            input_stream >> tempo;
            score.setTempo(tempo);
        }
        else if (keyword == "STAFF") {
            
        
            MusicalStaff staff;
            readStaff(input_stream, score, staff);
            score.addStaff(staff);
        }
        else {
            // Unknown keyword, ignore
        }
    }

    // Fail if SCORE-END was not found
}

std::shared_ptr<Waveform> ScoreReader::readWaveform(std::istream& input_stream, MusicalScore& score) const {
    std::string waveform_name, waveform_id;
    input_stream >> waveform_name >> waveform_id;
    bool made = false;
    // Check if waveform already exists
    std::shared_ptr<Waveform> waveform = score.getWaveforms().getWaveform(waveform_name);
    if (!waveform) {
        // Validate waveform type and create a new one
        if (!WaveformFactory::validStringId(waveform_id)) {
            return nullptr; // Invalid waveform ID
        }

        std::unique_ptr<Waveform> new_waveform = WaveformFactory::create(waveform_id, waveform_name);
        if (!new_waveform) {
            return nullptr; // Factory failed to create waveform
        }

        // Store waveform in the score
        waveform = std::move(new_waveform);
        score.getWaveforms().addWaveform(waveform_name, waveform);
        made = true;
    }

    std::string keyword;
    while (input_stream >> keyword) {
        if (keyword == "WAVEFORM-END") {
            return waveform; // Successfully read waveform
        } 
        else if (keyword == "AMPLITUDE") {
            double amplitude;
            input_stream >> amplitude;
            if (made){
            waveform->setAmplitude(amplitude);
            }
        } 
        else {
            return nullptr; // Unknown keyword encountered
        }
    }

    return nullptr; // Fail if WAVEFORM-END was not found
}





std::shared_ptr<Envelope> ScoreReader::readEnvelope(std::istream& input_stream, MusicalScore& score) const {
    
    std::string envelope_name, envelope_id;
    input_stream >> envelope_name >> envelope_id;
    bool made = false;
    std::shared_ptr<Envelope> envelope = score.getEnvelopes().getEnvelope(envelope_name);

    if (!envelope) {
        
        if (!EnvelopeFactory::validStringId(envelope_id)) {
            return nullptr; // Invalid waveform ID
        }

        std::unique_ptr<Envelope> new_envelope = EnvelopeFactory::create(envelope_id, envelope_name);
        if (!new_envelope) {
            return nullptr;
        }

        // Store waveform in the score
        envelope = std::move(new_envelope);
        score.getEnvelopes().addEnvelope(envelope_name, envelope);
        made = true;
    }
    
    std::string keyword;
    std::shared_ptr<ADSREnvelope> smolenvelope = nullptr;
    if (envelope_id == "AD"){
        smolenvelope = std::dynamic_pointer_cast<ADEnvelope>(envelope);
    } else if (envelope_id == "ADSR"){
        smolenvelope = std::dynamic_pointer_cast<ADSREnvelope>(envelope);
    }
    
    while (input_stream >> keyword) {
        if (keyword == "ENVELOPE-END") {
            return envelope; // Successfully read waveform
        } 
        else if (keyword == "MAXIMUM-AMPLITUDE") {
            double amplitude;
            input_stream >> amplitude;
            if (made){
            envelope->setMaximumAmplitude(amplitude);
            }
        }  else if(keyword == "ATTACK-SECONDS"){
            double val;
            input_stream >> val;
            if (made){
                smolenvelope->setAttackSeconds(val);
            }
        }else if(keyword == "DECAY-SECONDS"){
            double val;
            input_stream >> val;
            if (made){
                smolenvelope->setDecaySeconds(val);
            }
        }else if(keyword == "SUSTAIN-AMPLITUDE"){
            double val;
            input_stream >> val;
            if (made){
                smolenvelope->setSustainAmplitude(val);
            }
        }else if(keyword == "RELEASE-SECONDS"){
            double val;
            input_stream >> val;
            if (made){
                smolenvelope->setReleaseSeconds(val);
            }
        }
        else {
            return nullptr; // Unknown keyword encountered
        }
    }

    return nullptr; // Fail if WAVEFORM-END was not found
}


std::shared_ptr<Instrument> ScoreReader::readInstrument(std::istream& is, MusicalScore& score) const {
    std::string instrument_name;
    if (!(is >> instrument_name)) {
        return nullptr;
    }

    // Check if the instrument already exists
    std::shared_ptr<Instrument> existing = score.getInstrumentarium().getInstrument(instrument_name);
    std::shared_ptr<Waveform> waveform = nullptr;
    std::shared_ptr<Envelope> envelope = nullptr;

    std::string keyword;
    while (is >> keyword) {
        if (keyword == "INSTRUMENT-END") {
            if (existing) {
                return existing; // Return already existing instrument
            }
            if (waveform && envelope) {
                auto new_instrument = std::make_shared<Instrument>(instrument_name, waveform, envelope);
                score.getInstrumentarium().addInstrument(instrument_name, new_instrument);
                return new_instrument;
            } else {
                return nullptr; // Invalid instrument definition (missing waveform/envelope)
            }
        } else if (keyword == "WAVEFORM") {
            auto wf = readWaveform(is, score);
            if (!wf) {
                return nullptr;
            }
            waveform = wf;
        } else if (keyword == "ENVELOPE") {
            auto env = readEnvelope(is, score);
            if (!env) {
                return nullptr;
            }
            envelope = env;
        } else {
            return nullptr; // Unexpected keyword
        }
    }

    // If we reach here, input ended unexpectedly before INSTRUMENT-END
    return nullptr;
}

// In ScoreReader.cpp
void ScoreReader::readStaff(std::istream& is, MusicalScore& score, MusicalStaff& staff) const {
    std::string staff_name, instrument_name;
    is >> staff_name >> instrument_name;
   

    // Check if the instrument exists in the score
    std::shared_ptr<Instrument> instrument = score.getInstrumentarium().getInstrument(instrument_name);
    if (instrument == nullptr) {
        return; // Invalid instrument, do nothing
    }

    // Set staff's name and instrument
    staff.setName(staff_name);
    staff.setInstrument(instrument);
    std::string word;

    while (is >> word) {
        if (word == "STAFF-END") {
            break;
        }

        // Read the rest of the staff note
        double start_time = std::stod(word);  // first "word" is the start time
        std::string note_text;
        is >> note_text;                      // second word is the note duration+pitch (e.g., "qC2")

        Note note;
        note.set(note_text);                  // parse duration+pitch into Note object

        StaffNote staff_note(note, start_time);
        staff.addNote(staff_note);           // add note to the staff
        
    }
}