#include "WAVFile.h"
//amongus
WAVFile::WAVFile(int samples_per_second, int bits_per_sample)
    : samples_per_second(0), bits_per_sample(0) {
    setSamplesPerSecond(samples_per_second);
    setBitsPerSample(bits_per_sample);
}

int WAVFile::getSamplesPerSecond() const {
    return samples_per_second;
}

int WAVFile::getBitsPerSample() const {
    return bits_per_sample;
}

void WAVFile::setSamplesPerSecond(const int samples_per_sec) {
    if (samples_per_sec >= 1) {
        samples_per_second = samples_per_sec;
    }
}

void WAVFile::setBitsPerSample(const int bits_per_samp) {
    if (bits_per_samp % 8 == 0 && bits_per_samp > 0 && bits_per_samp < 64) {
        bits_per_sample = bits_per_samp;
    }
}

void WAVFile::open(const std::string& filename, std::ofstream& output_stream) {
    output_stream.open(filename, std::ios::binary);
}

void WAVFile::writeRIFFHeader(std::ostream& output_stream) {
    big_endian_io::write_string(output_stream,"RIFF");
    little_endian_io::write_4_bytes(output_stream, 0);
    big_endian_io::write_string(output_stream,"WAVE");
}

void WAVFile::writeFMTSubchunk(std::ostream& output_stream) {
    big_endian_io::write_string(output_stream,"fmt ");
    little_endian_io::write_4_bytes(output_stream, 16);
    little_endian_io::write_2_bytes(output_stream, 1);
    little_endian_io::write_2_bytes(output_stream, 2);
    little_endian_io::write_4_bytes(output_stream, samples_per_second);
    little_endian_io::write_4_bytes(output_stream, samples_per_second *2* bits_per_sample / 8);
    little_endian_io::write_2_bytes(output_stream, 2*bits_per_sample / 8);
    little_endian_io::write_2_bytes(output_stream, bits_per_sample);
}

void WAVFile::writeDataSubchunkHeader(std::ostream& output_stream) {
    big_endian_io::write_string(output_stream,"data");
    subchunk_position = output_stream.tellp();
    little_endian_io::write_4_bytes(output_stream, 0);
}

void WAVFile::writeOneTrackData(std::ostream& output_stream, const double track_data, int maximum_amplitude, int bytes_per_sample) {
    int value = (track_data * maximum_amplitude);
    if (bytes_per_sample == 1)
    {
    little_endian_io::write_1_bytes(output_stream, value);
    } else if (bytes_per_sample == 2)
    {
    little_endian_io::write_2_bytes(output_stream, value);
    } else if (bytes_per_sample == 3)
    {
    little_endian_io::write_3_bytes(output_stream, value);
    }else if (bytes_per_sample == 4)
    {
    little_endian_io::write_4_bytes(output_stream, value);
    }
}

void WAVFile::writeTracks(std::ostream& output_stream, const std::vector<AudioTrack>& tracks) {

    if (tracks.size() != 2) {
        return;
    }
    const AudioTrack& track1 = tracks[0];
    const AudioTrack& track2 = tracks[1];
    if (track1.getSize() != track2.getSize()){
        return;
    }

    const int bytes_per_sample = bits_per_sample / 8;
    const int maximum_amplitude = (1 << (bits_per_sample - 1)) - 1;
    for (unsigned int i = 0; i < track1.getSize(); i++) {
        const double value1 = track1.getValue(i);
        const double value2 = track2.getValue(i);

        writeOneTrackData(output_stream, value1,maximum_amplitude,bytes_per_sample);
        writeOneTrackData(output_stream, value2,maximum_amplitude,bytes_per_sample);
    }
}

void WAVFile::writeSizes(std::ostream& output_stream) {
    int file_size = output_stream.tellp();
    output_stream.seekp(4);
    little_endian_io::write_4_bytes(output_stream, file_size-8);
    output_stream.seekp(subchunk_position);
    little_endian_io::write_4_bytes(output_stream, file_size - 44);
}

void WAVFile::close(std::ofstream& output_stream) {
    output_stream.close();
}

void WAVFile::writeFile(const std::string& filename, const std::vector<AudioTrack>& tracks) {
    std::ofstream output_stream;
    open(filename, output_stream);
    writeFile(output_stream, tracks);
    close(output_stream);
}

void WAVFile::writeFile(std::ostream& output_stream, const std::vector<AudioTrack>& tracks) {
    writeRIFFHeader(output_stream);
    writeFMTSubchunk(output_stream);
    writeDataSubchunkHeader(output_stream);
    writeTracks(output_stream, tracks);
    writeSizes(output_stream);
}