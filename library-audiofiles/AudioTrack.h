#ifndef AUDIO_TRACK_H
#define AUDIO_TRACK_H

#include <vector>
#include <cmath>

class AudioTrack {
private:
    int samples_per_second;
    double seconds;
    std::vector<double> values;


public:
    AudioTrack();

    int getSamplesPerSecond() const;
    double getSeconds() const;
    unsigned int getSize() const;
    void setSamplesPerSecond(const int sps);
    void setSeconds(const double secs);
    void setSize(const int sps, const double secs);

    bool indexValid(const unsigned int i) const;
    double getValue(const unsigned int i) const;
    void setValue(const unsigned int i, const double value);

    AudioTrack operator*(const AudioTrack& rhs) const;

    void addAt(const AudioTrack& other_track, double offset_seconds);
protected:
    void resizeValues();
};

#endif