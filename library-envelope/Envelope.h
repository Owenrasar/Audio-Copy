#ifndef ENVELOPE_H
#define ENVELOPE_H

#include <string>
#include "AudioTrack.h"
extern const std::string MAXIMUM_AMPLITUDE;
extern const std::string ATTACK_SECONDS;
extern const std::string DECAY_SECONDS;
extern const std::string SUSTAIN_AMPLITUDE;
extern const std::string RELEASE_SECONDS;
class Envelope {
protected:
    std::string name;
    std::string type_name;
    double maximum_amplitude;

public:
    Envelope(const std::string& name, const std::string& type_name);
    Envelope(const std::string& name, const std::string& type_name, double amplitude);
    virtual ~Envelope();
    
    virtual void generateAmplitudes(double seconds, int samples_per_second, AudioTrack& track) const = 0;
    
    const std::string& getName() const;
    const std::string& getTypeName() const;
    double getMaximumAmplitude() const;
    
    void setName(const std::string& name);
    void setTypeName(const std::string& type_name);
    void setMaximumAmplitude(double amplitude);
};

#endif // ENVELOPE_H
