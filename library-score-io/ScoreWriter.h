#ifndef SCORE_WRITER_H
#define SCORE_WRITER_H

#include <iostream>
#include "MusicalScore.h"
#include "MusicalStaff.h"
#include "Instrument.h"
#include "Waveform.h"
#include "EnvelopeFactory.h"
#include <memory>

class ScoreWriter {
public:
    ScoreWriter();
    virtual ~ScoreWriter();

    void writeScore(std::ostream& output_stream, const MusicalScore& score) const;
    void writeInstrument(std::ostream& output_stream, const MusicalScore& score, const Instrument& instrument) const;
    void writeWaveform(std::ostream& output_stream, const MusicalScore& score, const Waveform& waveform) const;
    void writeEnvelope(std::ostream& output_stream, const MusicalScore& score, const Envelope& envelope) const;

    void writeStaff(std::ostream& os, const MusicalScore& score, const MusicalStaff& staff) const;
    void writeStaffNote(std::ostream& os, const MusicalScore& score, const StaffNote& staff_note) const;
    std::string getDurationLetter(const double duration) const;
    std::string formatNote(const Note& note) const;};

#endif // SCORE_WRITER_H