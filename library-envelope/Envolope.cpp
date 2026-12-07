#include "Envelope.h"

const std::string MAXIMUM_AMPLITUDE = "MAXIMUM-AMPLITUDE";
const std::string ATTACK_SECONDS = "ATTACK-SECONDS";
const std::string DECAY_SECONDS = "DECAY-SECONDS";
const std::string SUSTAIN_AMPLITUDE = "SUSTAIN-AMPLITUDE";
const std::string RELEASE_SECONDS = "RELEASE-SECONDS";
// Envelope class constructor
Envelope::Envelope(const std::string& name, const std::string& type_name)
    : name(name), type_name(type_name), maximum_amplitude(1.0) {}

// Envelope class constructor with amplitude initialization
Envelope::Envelope(const std::string& name, const std::string& type_name, const double amplitude)
    : name(name), type_name(type_name), maximum_amplitude(amplitude) {
}

// Envelope class destructor (empty)
Envelope::~Envelope() {}

// Getter for name
const std::string& Envelope::getName() const {
    return name;
}

// Getter for type_name
const std::string& Envelope::getTypeName() const {
    return type_name;
}

// Getter for maximum amplitude
double Envelope::getMaximumAmplitude() const {
    return maximum_amplitude;
}

// Setter for name
void Envelope::setName(const std::string& name) {
    this->name = name;
}

// Setter for type_name
void Envelope::setTypeName(const std::string& type_name) {
    this->type_name = type_name;
}

// Setter for maximum amplitude
void Envelope::setMaximumAmplitude(const double amplitude) {
    if (amplitude > 0) {
        maximum_amplitude = amplitude;
    }
}