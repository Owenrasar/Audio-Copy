#include "WavWriter.h"
#include <vector>
#include <string>

WavWriter::WavWriter() {}

WavWriter::~WavWriter() {}

void WavWriter::writeWavFromScore(const MusicalScore& score,
                                  int samples_per_second,
                                  int bits_per_sample,
                                  const std::string& wav_filename) const
{
    
    // Render the score into audio channels
    std::vector<AudioTrack> channels;
    score.renderWavChannels(samples_per_second, channels);

    // Create WAVFile object and write the channels to a .wav file
    
    WAVFile wav_file(samples_per_second, bits_per_sample);

    
    wav_file.writeFile(wav_filename, channels);
}
