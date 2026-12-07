#ifndef WAVEFORMFACTORY_H
#define WAVEFORMFACTORY_H

#include <string>

#include <cmath>
#include <algorithm>

#include <vector>
#include <memory>
#include "Waveform.h"
#include "SineWaveform.h"
#include "SquareWaveform.h"
#include "SawtoothWaveform.h"
#include "TriangleWaveform.h"

#include "AudioTrack.h"



class WaveformFactory {

public:
    enum WaveformId {WF_SINE,WF_SQUARE,WF_SAWTOOTH,WF_TRIANGLE,WF_ERROR};
    const static std::vector<std::string> WaveformName;
    static std::unique_ptr<Waveform> create(WaveformId id, const std::string& name);
    static std::unique_ptr<Waveform> create(const std::string& id, const std::string& name);
    static WaveformId stringToWaveformId(const std::string& id);
    static bool validStringId(const std::string& id);
    virtual ~WaveformFactory() = default;

};

#endif