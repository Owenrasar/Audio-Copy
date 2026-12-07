#ifndef ADSRENV_H
#define ADSRENV_H

#include "Envelope.h"
#include "AudioTrack.h"
#include <string>

class ADSREnvelope : public Envelope {
public:
    // Constructors
    ADSREnvelope(const std::string& name, const std::string& type_name);
    ADSREnvelope(const std::string& name, const std::string& type_name, const double maximum_amplitude,
                 const double attack_seconds, const double decay_seconds, const double sustain_amplitude,
                 const double release_seconds);
    ADSREnvelope(const std::string& name);
    ADSREnvelope(const std::string& name, const double maximum_amplitude, const double attack_seconds,
                 const double decay_seconds, const double sustain_amplitude, const double release_seconds);

    // Destructor
    virtual ~ADSREnvelope();

    // Getter Methods
    double getAttackSeconds() const;
    double getDecaySeconds() const;
    double getSustainAmplitude() const;
    double getReleaseSeconds() const;

    // Setter Methods
    void setAttackSeconds(const double attack_seconds);
    void setDecaySeconds(const double decay_seconds);
    void setSustainAmplitude(const double sustain_amplitude);
    void setReleaseSeconds(const double release_seconds);

    // Method to generate amplitudes
    virtual void generateAmplitudes(const double seconds, const int samples_per_second, AudioTrack& track) const;

    // Helper methods to assign amplitudes
    void assignAttackAmplitudes(const int begin, const int end, AudioTrack& track, const double a0, const double a1) const;
    void assignDecayAmplitudes(const int begin, const int end, AudioTrack& track, const double a0, const double a1) const;
    void assignSustainAmplitudes(const int begin, const int end, AudioTrack& track, const double a0) const;
    void assignReleaseAmplitudes(const int begin, const int end, AudioTrack& track, const double a0, const double a1) const;

private:
    double attack_seconds;   // Attack duration in seconds
    double decay_seconds;    // Decay duration in seconds
    double sustain_amplitude; // Sustain amplitude
    double release_seconds;  // Release duration in seconds
};

#endif // ADSRENV_H
