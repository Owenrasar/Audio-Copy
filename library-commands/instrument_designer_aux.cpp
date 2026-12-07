#include "instrument_designer_aux.h"

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <sstream>

void listWaveformsUI(ApplicationData& app_data) {
    Waveforms& forms = app_data.getWaveforms();
    for(auto iter = forms.begin(); iter != forms.end();iter++ ){
        app_data.getOutputStream() << iter->first << " : " << iter->second->getName() << " " << iter->second->getTypeName() << " " << iter->second->getAmplitude() << "\n";
    }
}

void addWaveformUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Waveform name: ");
    std::string type = app_data.getString("Waveform type: ");
    std::unique_ptr<Waveform> newWaveform = WaveformFactory::create(type, name);
    if (!newWaveform) {
        app_data.getOutputStream() << "Unable to create a waveform of type '" << type << "'\n";
        return;
    }

    double amp = app_data.getDouble("Amplitude: ");
    newWaveform->setAmplitude(amp);
    Waveforms& forms = app_data.getWaveforms();
    forms.addWaveform(name,std::move(newWaveform));
}

void editWaveformUI(ApplicationData& app_data) {
    //error::Unable to find a waveform with name 'barney'.
    Waveforms& forms = app_data.getWaveforms();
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

void listEnvelopesUI(ApplicationData& app_data) {
    Envelopes& loops = app_data.getEnvelopes();
    for(auto iter = loops.begin(); iter != loops.end();iter++ ){
        app_data.getOutputStream() << iter->first << " : " << iter->second->getName() << " " << iter->second->getTypeName() << " " << iter->second->getMaximumAmplitude() << "\n";

    }
}

void addEnvelopeUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Envelope name: ");
    std::string type = app_data.getString("Envelope type: ");
    double maximum_amplitude = app_data.getDouble("Maximum amplitude: ");

    std::unique_ptr<Envelope> newEnvelope = EnvelopeFactory::create(type, name);
    
    if (!newEnvelope){
        app_data.getOutputStream() << "Unable to create an envelope of type '"<<type<<"'\n";
        return;
    }
    newEnvelope->setMaximumAmplitude(maximum_amplitude);
    std::shared_ptr<Envelope> sharedEnvelope = std::move(newEnvelope);
        if (type == "ADSR") {
            double attack_seconds = app_data.getDouble("Attack seconds: ");

            double decay_seconds = app_data.getDouble("Decay seconds: ");

            double sustain_amplitude = app_data.getDouble("Sustain amplitude: ");

            double release_seconds = app_data.getDouble("Release seconds: ");
            
            

            std::shared_ptr<ADSREnvelope> newerEnvelope = std::dynamic_pointer_cast<ADSREnvelope>(sharedEnvelope);
            newerEnvelope->setAttackSeconds(attack_seconds);
            newerEnvelope->setDecaySeconds(decay_seconds); 
            newerEnvelope->setSustainAmplitude(sustain_amplitude); 
            newerEnvelope->setReleaseSeconds(release_seconds);  
        } else if (type == "AD") {
            double attack_seconds = app_data.getDouble("Attack seconds: ");

            std::shared_ptr<ADEnvelope> newerEnvelope = std::dynamic_pointer_cast<ADEnvelope>(sharedEnvelope);
            newerEnvelope->setAttackSeconds(attack_seconds);
        }
        
        Envelopes& lops = app_data.getEnvelopes();
        lops.addEnvelope(name,std::move(sharedEnvelope));
}

void editEnvelopeUI(ApplicationData& app_data) {
    Envelopes& envelopes = app_data.getEnvelopes();
    std::string envelopeName = app_data.getString("Envelope name: ");
    
    std::shared_ptr<Envelope> envelope = envelopes.getEnvelope(envelopeName);
    if (!envelope) {
        app_data.getOutputStream() << "Unable to find an envelope with name '" << envelopeName << "'.\n";
        return;
    }
    std::ostringstream stream;

    double maxAmp = envelope->getMaximumAmplitude();
    stream.str(""); 
        
    stream << "Maximum amplitude(" << maxAmp << "): ";
        
    maxAmp = app_data.getDouble(stream.str());

    envelope->setMaximumAmplitude(maxAmp);

    std::string type = envelope->getTypeName();

    if (type == "AD") {

        std::shared_ptr<ADEnvelope> adEnvelope = std::dynamic_pointer_cast<ADEnvelope>(envelope);
        if (adEnvelope) {
            double attack_seconds = adEnvelope->getAttackSeconds();
            stream.str(""); 

            // Attack seconds
            stream << "Attack seconds(" << attack_seconds << "): ";
            attack_seconds = app_data.getDouble(stream.str());
            adEnvelope->setAttackSeconds(attack_seconds);
        }
    } else if (type == "ADSR") {
        std::shared_ptr<ADSREnvelope> adsrEnvelope = std::dynamic_pointer_cast<ADSREnvelope>(envelope);
        if (adsrEnvelope) {
            double attack_seconds = adsrEnvelope->getAttackSeconds();
            double decay_seconds = adsrEnvelope->getDecaySeconds();
            double sustain_amplitude = adsrEnvelope->getSustainAmplitude();
            double release_seconds = adsrEnvelope->getReleaseSeconds();

            stream.str(""); 

            // Attack seconds
            stream << "Attack seconds(" << attack_seconds << "): ";
            attack_seconds = app_data.getDouble(stream.str());

            // Decay seconds
            stream.str("");  // Clear the previous contents of the stringstream
            stream << "Decay seconds(" << decay_seconds << "): ";
            decay_seconds = app_data.getDouble(stream.str());

            // Sustain amplitude
            stream.str("");  // Clear the previous contents of the stringstream
            stream << "Sustain amplitude(" << sustain_amplitude << "): ";
            sustain_amplitude = app_data.getDouble(stream.str());

            // Release seconds
            stream.str("");  // Clear the previous contents of the stringstream
            stream << "Release seconds(" << release_seconds << "): ";
            release_seconds = app_data.getDouble(stream.str());

            adsrEnvelope->setAttackSeconds(attack_seconds);
            adsrEnvelope->setDecaySeconds(decay_seconds);
            adsrEnvelope->setSustainAmplitude(sustain_amplitude);
            adsrEnvelope->setReleaseSeconds(release_seconds);
        }
    }
}

void listInstrumentsUI(ApplicationData& app_data) {
    Instrumentarium& instruments = app_data.getInstrumentarium();
    for (auto iter = instruments.begin(); iter != instruments.end(); iter++) {
        app_data.getOutputStream() << iter->first << " : " 
                                   << iter->second->getWaveform()->getName() << " "
                                   << iter->second->getEnvelope()->getName() << "\n";
    }
}

void addInstrumentUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Instrument name: ");
    std::string waveformName = app_data.getString("Waveform name: ");
    std::string envelopeName = app_data.getString("Envelope name: ");

    Waveforms& waveforms = app_data.getWaveforms();
    Envelopes& envelopes = app_data.getEnvelopes();

    std::shared_ptr<Waveform> waveform = waveforms.getWaveform(waveformName);
    std::shared_ptr<Envelope> envelope = envelopes.getEnvelope(envelopeName);

    if (!waveform) {
        app_data.getOutputStream() << waveformName << " does not name a waveform in this application.\n";
        return;
    }

    if (!envelope) {
        app_data.getOutputStream() << envelopeName << " does not name an envelope in this application.\n";
        return;
    }

    std::unique_ptr<Instrument> newInstrument = std::make_unique<Instrument>(name, waveform, envelope);
    Instrumentarium& instruments = app_data.getInstrumentarium();
    instruments.addInstrument(name, std::move(newInstrument));
}

void editInstrumentUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Instrument name: ");
    Instrumentarium& instruments = app_data.getInstrumentarium();
    std::shared_ptr<Instrument> instrument = instruments.getInstrument(name);

   

    std::string waveformName = app_data.getString("Waveform name: ");
    std::string envelopeName = app_data.getString("Envelope name: ");

    Waveforms& waveforms = app_data.getWaveforms();
    Envelopes& envelopes = app_data.getEnvelopes();

    std::shared_ptr<Waveform> waveform = waveforms.getWaveform(waveformName);
    std::shared_ptr<Envelope> envelope = envelopes.getEnvelope(envelopeName);
    if (!instrument) {
        app_data.getOutputStream() << name << " does not name an instrument in this application.\n";
        return;
    }
    if (!waveform) {
        app_data.getOutputStream() << waveformName << " does not name a waveform in this application.\n";
        return;
    }

    if (!envelope) {
        app_data.getOutputStream() << envelopeName << " does not name an envelope in this application.\n";
        return;
    }

    instrument->setWaveform(waveform);
    instrument->setEnvelope(envelope);
}

void put_frequency_in_register(ApplicationData& app_data) {
    double frequency;   
    frequency = app_data.getDouble("Frequency: ");

    app_data.setDoubleRegister(0,frequency);
}

void recordInstrumentNoteUI(ApplicationData& app_data) {
     std::string name = app_data.getString("Instrument name: ");
    Instrumentarium& instruments = app_data.getInstrumentarium();
    std::shared_ptr<Instrument> instrument = instruments.getInstrument(name);
    
    put_frequency_in_register(app_data);

    fill_audio_track_from_instrument(app_data, instrument);

    std::vector<AudioTrack>& trackVector = app_data.getChannels();
    trackVector.resize(2);
    trackVector[0] = app_data.audioTrack;
    trackVector[1] = app_data.audioTrack;

    save_wav_file(app_data);
}

void config(ApplicationData& app_data){
    configure_audio_track_and_wav_file(app_data);
}

void removeWaveformUI(ApplicationData& app_data){
     //error::Unable to find a waveform with name 'barney'.
     Waveforms& forms = app_data.getWaveforms();
     std::string findName = app_data.getString("Waveform name: ");
     std::shared_ptr<Waveform> newWaveform = forms.getWaveform(findName);
     if (!newWaveform){
         app_data.getOutputStream() << "Unable to find a waveform with name '"<<findName<<"'.\n";
     } else{
        forms.removeWaveform(findName);
     }
}

int register_instrument_designer_commands(ApplicationData& app_data) {
    register_menu_test_commands(app_data);
    
    app_data.addAction({"list-waveforms", listWaveformsUI, "List waveforms in the inventory."});
    app_data.addAction({"add-waveform", addWaveformUI, "Add waveform to the inventory."});
    app_data.addAction({"edit-waveform", editWaveformUI, "Edit waveform in the inventory."});
    app_data.addAction({"list-envelopes", listEnvelopesUI, "List envelopes in the inventory."});
    app_data.addAction({"add-envelope", addEnvelopeUI, "Add envelope to the inventory."});
    app_data.addAction({"edit-envelope", editEnvelopeUI, "Edit envelope in the inventory."});
    app_data.addAction({"list-instruments", listInstrumentsUI, "List instruments in the inventory."});
    app_data.addAction({"add-instrument", addInstrumentUI, "Add instrument to the inventory."});
    app_data.addAction({"edit-instrument", editInstrumentUI, "Edit instrument in the inventory."});
    app_data.addAction({"record-instrument-note", recordInstrumentNoteUI, "Record a note for an instrument to a WAV file."});
    app_data.addAction({"configure-audio-track-and-wav-file", configure_audio_track_and_wav_file, "Configure meta data for the audio track and WAV file."});
    app_data.addAction({"remove-waveform", removeWaveformUI, "Remove waveform from the inventory."});
    
    app_data.addAction({"configure-audio-quality", configureAudioQualityUI, "Configure the sample rate and bit depth."});
    app_data.addAction({"configure-duration", configureTrackDurationUI, "Configure the audio track duration."});
    
    return 0;
}

int instrument_designer(ApplicationData& app_data) {
    register_instrument_designer_commands(app_data);
    app_data.mainLoop();
    return 0;
}

void configureAudioQualityUI(ApplicationData& app_data){
    std::string name = app_data.getString("Quality: ");
    int rate = 0;
    int bits = 0;
    if (name == "low"){
        rate = 8000;
        bits = 8;
    } else if (name == "mid"){
        rate = 16000;
        bits = 16;
    } else if (name == "high") {
        rate = 32000;
        bits = 16;
    } else if (name == "CD") {
        rate = 44100;
        bits = 16;
    } else {
        app_data.getOutputStream() << "The quality '"<<name<<"' is not known.\n";
        return;
    }
    app_data.getAudioTrack().setSamplesPerSecond(rate);
    app_data.getWAVFile().setSamplesPerSecond(rate);
    app_data.getWAVFile().setBitsPerSample(bits);

}

void configureTrackDurationUI(ApplicationData& app_data){
    double secs = app_data.getDouble("Seconds: ");
    app_data.getAudioTrack().setSeconds(secs);
}