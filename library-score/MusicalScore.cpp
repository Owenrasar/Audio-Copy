#include "MusicalScore.h"

MusicalScore::MusicalScore() : tempo(100.0) {}

MusicalScore::MusicalScore(const TimeSignature& ts, const double t) : time_signature(ts), tempo(t) {}

Waveforms& MusicalScore::getWaveforms() {
    return waveforms;
}

const Waveforms& MusicalScore::getWaveforms() const {
    return waveforms;
}

Envelopes& MusicalScore::getEnvelopes() {
    return envelopes;
}

const Envelopes& MusicalScore::getEnvelopes() const {
    return envelopes;
}
Instrumentarium& MusicalScore::getInstrumentarium() {
    return instrumentarium;
}

const Instrumentarium& MusicalScore::getInstrumentarium() const {
    return instrumentarium;
}

TimeSignature& MusicalScore::getTimeSignature() {
    return time_signature;
}

const TimeSignature& MusicalScore::getTimeSignature() const {
    return time_signature;
}

double MusicalScore::getTempo() const {
    return tempo;
}

void MusicalScore::setTempo(const double t) {
    if (t > 0) tempo = t;
}


void MusicalScore::addStaff(const MusicalStaff& staff) {
    staves.addStaff(staff.getName(),staff);
}

MusicalStaff& MusicalScore::getStaff(const std::string& name) {
    return staves.getStaff(name);
}

const MusicalStaff& MusicalScore::getStaff(const std::string& name) const {
    return staves.getStaff(name);
}

MusicalStaves& MusicalScore::getStaves() {
    return staves;
}

const MusicalStaves& MusicalScore::getStaves() const {
    return staves;
}

void MusicalScore::renderStaff(const MusicalStaff& staff, const int samples_per_second, AudioTrack& track) const {
    staff.render(time_signature, tempo, samples_per_second, track);
}

void MusicalScore::renderStaves(const int samples_per_second, std::map<std::string, AudioTrack>& tracks) const {
    for (const auto& [name, staff] : staves) {
        AudioTrack track;
        
        renderStaff(staff, samples_per_second, track);
        tracks[name] = std::move(track);
    }
}


void MusicalScore::renderWavChannels(const int samples_per_second, std::vector<AudioTrack>& channels) const {
    std::map<std::string, AudioTrack> tracks;
    
    
    renderStaves(samples_per_second, tracks);
    
    
    for (auto& [_, track] : tracks) {
        channels.push_back(std::move(track));
    }
}