#include "Instrument.h"

#include <iostream>

Instrument::Instrument() : name(""), waveform(nullptr), envelope(nullptr) {}

Instrument::Instrument(const std::string& name, std::shared_ptr<Waveform> waveform, std::shared_ptr<Envelope> envelope)
    : name(name), waveform(waveform), envelope(envelope) {}

Instrument::~Instrument() {}

const std::string& Instrument::getName() const {
    return name;
}

std::shared_ptr<Waveform> Instrument::getWaveform() const {
    return waveform;
}

std::shared_ptr<Envelope> Instrument::getEnvelope() const {
    return envelope;
}

void Instrument::setName(const std::string& name) {
    this->name = name;
}

void Instrument::setWaveform(std::shared_ptr<Waveform> waveform) {
    this->waveform = waveform;
}

void Instrument::setEnvelope(std::shared_ptr<Envelope> envelope) {
    this->envelope = envelope;
}

void Instrument::generateSamples(double frequency, double seconds, int samples_per_second, AudioTrack& track) const {
    
    AudioTrack waveformTrack;
    waveformTrack.setSize(samples_per_second, seconds);
    waveform->generateSamples(frequency, seconds,samples_per_second, waveformTrack);

    AudioTrack envelopeTrack;
    envelopeTrack.setSize(samples_per_second, seconds);
    envelope->generateAmplitudes(seconds,samples_per_second, envelopeTrack);
    
    track = waveformTrack * envelopeTrack;
    
}