#include "AudioTrack.h"

AudioTrack::AudioTrack() : samples_per_second(0), seconds(0.0) {}

int AudioTrack::getSamplesPerSecond() const {
    return samples_per_second;
}

double AudioTrack::getSeconds() const {
    return seconds;
}

unsigned int AudioTrack::getSize() const {
    return values.size();
}

void AudioTrack::setSamplesPerSecond(const int sps) {
    if (sps > 0) {
        samples_per_second = sps;
        resizeValues();
    }
}

void AudioTrack::setSeconds(const double secs) {
    if (secs > 0) {
        seconds = secs;
        resizeValues();
    }
}

void AudioTrack::setSize(const int sps, const double secs) {
    if (sps > 0 && secs > 0) {
        samples_per_second = sps;
        seconds = secs;
        resizeValues();
    }
}

bool AudioTrack::indexValid(const unsigned int i) const {
    return i < values.size();
}

double AudioTrack::getValue(const unsigned int i) const {
    if (indexValid(i)) {
        return values[i];
    }
    return -INFINITY;
}

void AudioTrack::setValue(const unsigned int i, const double value) {
    if (indexValid(i)) {
        values[i] = value;
    }
}

void AudioTrack::resizeValues() {
    
    values.resize(0, 0.0);
    values.resize((samples_per_second * seconds), 0.0);
}

AudioTrack AudioTrack::operator*(const AudioTrack& rhs) const{
    if (this->samples_per_second != rhs.getSamplesPerSecond() || this->seconds != rhs.getSeconds()) {
        return AudioTrack();
    }
    AudioTrack newTrack;
    newTrack.setSize(this->samples_per_second,this->seconds);
        for (int i = 0; i < this->values.size(); ++i) {
            double num = this->values[i] * rhs.getValue(i);
            newTrack.setValue(i,num);
        }
        return newTrack;
}

void AudioTrack::addAt(const AudioTrack& other_track, double offset_seconds) {
    unsigned int offset_index = static_cast<unsigned int>(offset_seconds * samples_per_second);

    if (values.size() < offset_index + other_track.values.size()) {
        values.resize(offset_index + other_track.values.size(), 0.0f);
    }

    for (unsigned int i = 0; i < other_track.values.size(); ++i) {
        values[offset_index + i] += other_track.values[i];
    }
}