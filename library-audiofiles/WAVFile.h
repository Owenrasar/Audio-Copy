#ifndef WAVFILE_H
#define WAVFILE_H

#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include "AudioTrack.h"
#include "endian_io.h"

class WAVFile {
private:
    int samples_per_second;
    int bits_per_sample;

    unsigned int subchunk_position;
protected:
    void open(const std::string& filename, std::ofstream& output_stream);

    void writeRIFFHeader(std::ostream& output_stream);

    void writeFMTSubchunk(std::ostream& output_stream);

    void writeDataSubchunkHeader(std::ostream& output_stream);

    void writeOneTrackData(std::ostream& output_stream, const double track_data, int maximum_amplitude, int bytes_per_sample);

    void writeTracks(std::ostream& output_stream, const std::vector<AudioTrack>& tracks);

    void writeSizes(std::ostream& output_stream);

    void close(std::ofstream& output_stream);
public:
    WAVFile(int samples_per_second, int bits_per_sample);

    int getSamplesPerSecond() const;
    int getBitsPerSample() const;

    void setSamplesPerSecond(const int samples_per_sec);
    void setBitsPerSample(const int bits_per_samp);

    void writeFile(const std::string& filename, const std::vector<AudioTrack>& tracks);
    void writeFile(std::ostream& output_stream, const std::vector<AudioTrack>& tracks);

    int getNumberOfChannels() const;
    void setNumberOfChannels(const int number_of_channels);
};

#endif