#include "Frequency.h"

#include <cmath>
#include <map>
#include <string>

using std::map;
using std::string;

// Static variable definitions
double Frequency::trt = std::pow(2.0, 1.0 / 12.0); // twelfth root of 2
map<string, double> Frequency::smFrequencies = Frequency::generateFrequencies();

// Static method implementations

double Frequency::getFrequency(const std::string& note) {
    auto it = smFrequencies.find(note);
    if (it != smFrequencies.end()) {
        return it->second;
    } else {
        return 0.0;
    }
}

double Frequency::computeFactor(const unsigned int& octaves, const unsigned int& keys) {
    return std::pow(2.0, static_cast<double>(octaves)) * std::pow(trt, static_cast<double>(keys));
}

double Frequency::moveLeft(const double& frequency, const unsigned int& octaves, const unsigned int& keys) {
    return frequency / computeFactor(octaves, keys);
}

double Frequency::moveRight(const double& frequency, const unsigned int& octaves, const unsigned int& keys) {
    return frequency * computeFactor(octaves, keys);
}

map<string, double> Frequency::generateFrequencies() {
    map<string, double> frequencies;

    const string notes[12] = {
        "C", "C#", "D", "D#", "E", "F",
        "F#", "G", "G#", "A", "A#", "B"
    };

    const map<string, string> enharmonics = {
        {"C#", "Db"}, {"D#", "Eb"}, {"F#", "Gb"},
        {"G#", "Ab"}, {"A#", "Bb"}
    };

    // Reference note
    double a4 = 440.0;
    int a4_octave = 4;
    int a4_index = 9; // A is the 10th key (index 9) in the 12-note sequence

    // First compute C0
    int c0_index_from_a4 = (a4_octave * 12 + a4_index) - 0; // semitones from C0 to A4
    double c0 = moveLeft(a4, c0_index_from_a4 / 12, c0_index_from_a4 % 12);

    // Now generate all notes from C0 to B9
    for (int octave = 0; octave <= 9; ++octave) {
        for (int i = 0; i < 12; ++i) {
            string note = notes[i] + std::to_string(octave);
            double freq = moveRight(c0, octave, i);
            frequencies[note] = freq;

            // Add enharmonic equivalents if applicable
            auto it = enharmonics.find(notes[i]);
            if (it != enharmonics.end()) {
                string alt_note = it->second + std::to_string(octave);
                frequencies[alt_note] = freq;
            }
        }
    }

    return frequencies;
}