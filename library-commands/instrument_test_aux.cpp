#include "instrument_test_aux.h"
#include <iostream>

//swag

std::shared_ptr<Waveform> choose_waveform(ApplicationData& app_data) {
    std::string choice = app_data.getString("Waveform style: ");

    if (choice == "sine") {
        return std::make_shared<SineWaveform>("");
    } else if (choice == "square") {
        return std::make_shared<SquareWaveform>("");
    } else {
        app_data.getOutputStream() << "Waveform style '" << choice << "' is not known.\n";
        return nullptr;
    }
}


std::shared_ptr<Envelope> choose_envelope(ApplicationData& app_data) {
       std::string envelope_style = app_data.getString("Envelope style: ");

        double maximum_amplitude = app_data.getDouble("Maximum amplitude: ");
    
        std::unique_ptr<Envelope> envelope;
    
        if (envelope_style == "ADSR") {
            double attack_seconds = app_data.getDouble("Attack seconds: ");
    
            double decay_seconds = app_data.getDouble("Decay seconds: ");
    
            double release_seconds = app_data.getDouble("Release seconds: ");
    
            double sustain_amplitude = app_data.getDouble("Sustain amplitude: ");
    
            return std::make_unique<ADSREnvelope>("env",maximum_amplitude, attack_seconds, decay_seconds, sustain_amplitude, release_seconds);
        } else if (envelope_style == "AD") {
            double attack_seconds = app_data.getDouble("Attack seconds: ");
    
            return std::make_unique<ADEnvelope>("env",maximum_amplitude, attack_seconds);
        } else {
            app_data.getOutputStream() << "Envelope style '" << envelope_style << "' is not known.\n";
            return nullptr;
        }
            
}

std::shared_ptr<Instrument> create_instrument(ApplicationData& app_data) {
    std::shared_ptr<Waveform> waveform = choose_waveform(app_data);
    std::shared_ptr<Envelope> envelope = choose_envelope(app_data);
    
    return std::make_shared<Instrument>("", waveform, envelope);
}

void fill_audio_track_from_instrument(ApplicationData& app_data, std::shared_ptr<Instrument> instrument_ptr) {
    double frequency = app_data.getDoubleRegister(0);
    AudioTrack& track = app_data.audioTrack;
    
    instrument_ptr->generateSamples(frequency, track.getSeconds(), track.getSamplesPerSecond(), track);
}


int instrument_test(ApplicationData& app_data) {
    
    configure_audio_track_and_wav_file(app_data);

    std::shared_ptr<Instrument> instrument = create_instrument(app_data);

    app_data.setDoubleRegister(0,app_data.getDouble("Frequency: "));

    fill_audio_track_from_instrument(app_data, instrument);

    std::vector<AudioTrack>& trackVector = app_data.getChannels();
    trackVector.resize(2);
    trackVector[0] = app_data.audioTrack;
    trackVector[1] = app_data.audioTrack;

    save_wav_file(app_data);
    
    return 0;
}
