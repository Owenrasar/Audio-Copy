#include "ScoreWriter.h"
#include <cmath>  // for std::abs
#include <iomanip> // for std::setprecision

ScoreWriter::ScoreWriter() {}

ScoreWriter::~ScoreWriter() {}

void ScoreWriter::writeScore(std::ostream& output_stream, const MusicalScore& score) const {
    output_stream << "SCORE\n";

    output_stream << "  TIME-SIGNATURE "
              << score.getTimeSignature().getBeatsPerBar() << " "
              << score.getTimeSignature().getBeatValue() << "\n";

    output_stream << "  TEMPO " << score.getTempo() << "\n\n";

    for (const auto& waveform : score.getWaveforms()) {
        writeWaveform(output_stream, score, *waveform.second);
    }

    for (const auto& envelope : score.getEnvelopes()) {
        writeEnvelope(output_stream, score, *envelope.second);
    }

    for (const auto& instrument : score.getInstrumentarium()) {
        writeInstrument(output_stream, score, *instrument.second);
    }

    for (const auto& staff : score.getStaves()) {
        writeStaff(output_stream, score, staff.second); // Assuming `staff.second` is the MusicalStaff object
    }
    
    output_stream << "SCORE-END\n";
}

void ScoreWriter::writeInstrument(std::ostream& output_stream, const MusicalScore& score, const Instrument& instrument) const {
    output_stream << "  INSTRUMENT " << instrument.getName() << "\n";
    writeWaveform(output_stream, score, *instrument.getWaveform());
    writeEnvelope(output_stream, score, *instrument.getEnvelope());
    output_stream << "  INSTRUMENT-END\n\n";
}

void ScoreWriter::writeWaveform(std::ostream& output_stream, const MusicalScore& score, const Waveform& waveform) const {
    output_stream << "    WAVEFORM " << waveform.getName() << " " << waveform.getTypeName() << "\n";

    output_stream << "      AMPLITUDE " << waveform.getAmplitude() << "\n";

    output_stream << "    WAVEFORM-END\n\n";
}

void ScoreWriter::writeEnvelope(std::ostream& output_stream, const MusicalScore& score, const Envelope& envelope) const {
    output_stream << "    ENVELOPE " << envelope.getName() << " " << envelope.getTypeName() << "\n";

    if (envelope.getTypeName() == "AD") {
        const ADEnvelope* smolenvelope = dynamic_cast<const ADEnvelope*>(&envelope);
        if (envelope.getMaximumAmplitude() != 0.0)
            output_stream << "      MAXIMUM-AMPLITUDE " << envelope.getMaximumAmplitude() << "\n";
            output_stream << "      ATTACK-SECONDS " << smolenvelope->getAttackSeconds() << "\n";
}
    if (envelope.getTypeName() == "ADSR") {
        const ADSREnvelope* smolenvelope = dynamic_cast<const ADSREnvelope*>(&envelope);
            output_stream << "      MAXIMUM-AMPLITUDE " << envelope.getMaximumAmplitude() << "\n";
            output_stream << "      ATTACK-SECONDS " << smolenvelope->getAttackSeconds() << "\n";
            output_stream << "      DECAY-SECONDS " << smolenvelope->getDecaySeconds() << "\n";
            output_stream << "      SUSTAIN-AMPLITUDE " << smolenvelope->getSustainAmplitude() << "\n";
            output_stream << "      RELEASE-SECONDS " << smolenvelope->getReleaseSeconds() << "\n";
    }

    output_stream << "    ENVELOPE-END\n\n";
}

std::string ScoreWriter::getDurationLetter(const double duration) const {
    const std::pair<double, std::string> durations[] = {
        {1.0 / 16.0, "s"},
        {1.0 / 8.0, "e"},
        {1.0 / 4.0, "q"},
        {1.0 / 2.0, "h"},
        {1.0 / 1.0, "w"}
    };

    double closestDiff = std::abs(duration - durations[0].first);
    std::string closest = durations[0].second;

    for (const auto& [val, letter] : durations) {
        double diff = std::abs(duration - val);
        if (diff < closestDiff) {
            closestDiff = diff;
            closest = letter;
        }
    }

    return closest;
}

std::string ScoreWriter::formatNote(const Note& note) const {
    return getDurationLetter(note.getDuration()) + note.getName();
}

void ScoreWriter::writeStaffNote(std::ostream& os, const MusicalScore& score, const StaffNote& staff_note) const {
    os << "    "
       << staff_note.getStart() << " "
       << formatNote(staff_note.getNote()) << "\n";
}

void ScoreWriter::writeStaff(std::ostream& os, const MusicalScore& score, const MusicalStaff& staff) const {
    os << "  STAFF " << staff.getName() << " " << staff.getInstrument()->getName() << "\n";

    for (const auto& staff_note : staff.getNotes()) {
        writeStaffNote(os, score, staff_note);
    }

    os << "  STAFF-END\n\n";
}