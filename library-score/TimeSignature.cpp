#include "TimeSignature.h"

TimeSignature::TimeSignature() : beats_per_bar(4), beat_value(4) {}

TimeSignature::TimeSignature(const int beats, const int beatVal) {
    setBeatsPerBar(beats);
    setBeatValue(beatVal);
}

int TimeSignature::getBeatsPerBar() const {
    return beats_per_bar;
}

int TimeSignature::getBeatValue() const {
    return beat_value;
}

void TimeSignature::setBeatsPerBar(const int beats) {
    if (beats >= 1) beats_per_bar = beats;
}

void TimeSignature::setBeatValue(const int value) {
    if (value >= 1) beat_value = value;
}
