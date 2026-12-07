#include "Waveform.h"
#include <cmath>
#include <algorithm>
//bungus
const double two_pi = 6.283185307179586476925286766559;
const std::string AMPLITUDE = "AMPLITUDE";
Waveform::Waveform(const std::string& name, const std::string& type_name) 
    : name(name), type_name(type_name), amplitude(1.0) {}

Waveform::~Waveform() {}

const std::string& Waveform::getName() const { 
    return name; 
}
const std::string& Waveform::getTypeName() const {
     return type_name; 
}
double Waveform::getAmplitude() const { 
    return amplitude; 
}

void Waveform::setName(const std::string& nname) { 
    name = nname; 
}
void Waveform::setTypeName(const std::string& ntype_name) { 
    type_name = ntype_name; }
void Waveform::setAmplitude(const double namplitude) { 
    if (namplitude >= 0.0 && namplitude <= 1.0){
        amplitude=namplitude;
    }
}

double Waveform::computeSampleAngle(const double frequency, const double sample_number, const int samples_per_second) const {
    return (two_pi * sample_number * frequency) / samples_per_second;
}

double Waveform::computeSampleCyclePosition(const double frequency, const double sample_number, const int samples_per_second) const {
    double angle = computeSampleAngle(frequency, sample_number, samples_per_second);
    return std::fmod(angle, two_pi) / two_pi;
}

void Waveform::generateSamples(const double frequency, const double seconds, const int samples_per_second, AudioTrack& track) const {
    track.setSize(samples_per_second,seconds);
    int num = track.getSize();
    for (int i = 0; i < num; i++){
        track.setValue(i,generateOneSample(frequency,i,samples_per_second));
    }
}