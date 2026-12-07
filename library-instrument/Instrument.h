#ifndef INSTRUMENT_H
#define INSTRUMENT_H

#include <memory>
#include <string>
#include "Waveform.h"
#include "Envelope.h"
#include "AudioTrack.h"

class Instrument {
private:
    std::string name;
    std::shared_ptr<Waveform> waveform;
    std::shared_ptr<Envelope> envelope;

public:
    Instrument();

    Instrument(const std::string& name, std::shared_ptr<Waveform> waveform, std::shared_ptr<Envelope> envelope);

    virtual ~Instrument();

    const std::string& getName() const;
    std::shared_ptr<Waveform> getWaveform() const;
    std::shared_ptr<Envelope> getEnvelope() const;

    void setName(const std::string& name);
    void setWaveform(std::shared_ptr<Waveform> waveform);
    void setEnvelope(std::shared_ptr<Envelope> envelope);

    void generateSamples(double frequency, double seconds, int samples_per_second, AudioTrack& track) const;
};

#endif

