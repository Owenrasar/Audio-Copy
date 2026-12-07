#include "ADSREnvelope.h"
#include "AudioTrack.h"
#include <iostream>

// Constructor implementations
ADSREnvelope::ADSREnvelope(const std::string& name, const std::string& type_name)
    : Envelope(name, type_name), attack_seconds(0.0), decay_seconds(0.0), sustain_amplitude(0.5), release_seconds(0.0) {}

ADSREnvelope::ADSREnvelope(const std::string& name, const std::string& type_name, const double maximum_amplitude,
                           const double attack_seconds, const double decay_seconds, const double sustain_amplitude,
                           const double release_seconds)
    : Envelope(name, type_name, maximum_amplitude), attack_seconds(attack_seconds), decay_seconds(decay_seconds),
      sustain_amplitude(sustain_amplitude), release_seconds(release_seconds) {}

ADSREnvelope::ADSREnvelope(const std::string& name)
    : Envelope(name, "ADSR"), attack_seconds(0.0), decay_seconds(0.0), sustain_amplitude(0.5), release_seconds(0.0) {}

ADSREnvelope::ADSREnvelope(const std::string& name, const double maximum_amplitude, const double attack_seconds,
                           const double decay_seconds, const double sustain_amplitude, const double release_seconds)
    : Envelope(name, "ADSR", maximum_amplitude), attack_seconds(attack_seconds), decay_seconds(decay_seconds),
      sustain_amplitude(sustain_amplitude), release_seconds(release_seconds) {}

// Destructor
ADSREnvelope::~ADSREnvelope() {}

// Getter Methods
double ADSREnvelope::getAttackSeconds() const {
    return attack_seconds;
}

double ADSREnvelope::getDecaySeconds() const {
    return decay_seconds;
}

double ADSREnvelope::getSustainAmplitude() const {
    return sustain_amplitude;
}

double ADSREnvelope::getReleaseSeconds() const {
    return release_seconds;
}

// Setter Methods
void ADSREnvelope::setAttackSeconds(const double attack_seconds) {
    if (attack_seconds > 0.0) {
        this->attack_seconds = attack_seconds;
    }
}

void ADSREnvelope::setDecaySeconds(const double decay_seconds) {
    if (decay_seconds > 0.0) {
        this->decay_seconds = decay_seconds;
    }
}

void ADSREnvelope::setSustainAmplitude(const double sustain_amplitude) {
    if (sustain_amplitude >= 0.0) {
        this->sustain_amplitude = sustain_amplitude;
    }
}

void ADSREnvelope::setReleaseSeconds(const double release_seconds) {
    if (release_seconds > 0.0) {
        this->release_seconds = release_seconds;
    }
}

// Method to generate amplitudes for the audio track
void ADSREnvelope::generateAmplitudes(const double seconds, const int samples_per_second, AudioTrack& track) const {
    int total_samples = (seconds * samples_per_second);
    
    if (total_samples < (attack_seconds + decay_seconds + release_seconds) * samples_per_second) {
        return;
    }

    track.setSize(samples_per_second,seconds); // Set the track size

    int attack_samples = (attack_seconds * samples_per_second);
    int decay_samples = (decay_seconds * samples_per_second);
    int sustain_samples = total_samples - (attack_samples + decay_samples + (release_seconds * samples_per_second));
    int release_samples = (release_seconds * samples_per_second);

    unsigned int release_end = track.getSize();
    unsigned int release_start = samples_per_second * (seconds - release_seconds);

    assignAttackAmplitudes(0, attack_samples, track, 0.0, getMaximumAmplitude());

    assignDecayAmplitudes(attack_samples, attack_samples + decay_samples, track, getMaximumAmplitude(), sustain_amplitude);

    assignSustainAmplitudes(attack_samples + decay_samples, attack_samples + decay_samples + sustain_samples, track, sustain_amplitude);

    assignReleaseAmplitudes(release_start, release_end, track,sustain_amplitude, 0.0);
}

void ADSREnvelope::assignAttackAmplitudes(const int begin, const int end, AudioTrack& track, const double a0, const double a1) const {
    for (int i = begin; i < end; i++) {
        double num = ((a1 - a0) * (i - begin)) / (end - begin) + a0;
        track.setValue(i,num);
    }
    for (int i = end; i < track.getSize(); i++) {
        double num = a1;
        track.setValue(i,num);
    }
}

void ADSREnvelope::assignDecayAmplitudes(const int begin, const int end, AudioTrack& track, const double a0, const double a1) const {
    for (int i = begin; i < end; i++) {
        double num = ((a1 - a0) * (i - begin)) / (end - begin) + a0;
        track.setValue(i,num);
    }
    
}

void ADSREnvelope::assignSustainAmplitudes(const int begin, const int end, AudioTrack& track, const double a0) const {
    for (int i = begin; i < end; i++) {
        double num = a0;
        track.setValue(i,num);
    }
}

void ADSREnvelope::assignReleaseAmplitudes(const int begin, const int end, AudioTrack& track, const double a0, const double a1) const {
    for (int i = begin; i < end; ++i) {
        //double num = ((a1 - a0) * (i - begin)) / (end - begin) + a0;
        //assignReleaseAmplitudes(attack_samples + decay_samples + sustain_samples, total_samples, track,sustain_amplitude, 0.0);
        double num = a0 - (i - begin) * (a0/(end-begin));
        track.setValue(i,num);
    }
}