#include "MusicalStaff.h"

MusicalStaff::MusicalStaff() : name(""), instrument(nullptr), notes() {}
MusicalStaff::MusicalStaff(std::shared_ptr<Instrument> instrument) : name(""), instrument(instrument) {}
MusicalStaff::MusicalStaff(const std::string& name, std::shared_ptr<Instrument> instrument) : name(name), instrument(instrument) {}
MusicalStaff::MusicalStaff(const MusicalStaff& src) : name(src.name), instrument(src.instrument), notes(src.notes) {}
MusicalStaff::~MusicalStaff() {}

std::string MusicalStaff::toString() const {
    return name + " " + (instrument ? instrument->getName() : "null");
}

const std::string& MusicalStaff::getName() const {
    return name;
}

void MusicalStaff::setName(const std::string& name) {
    this->name = name;
}

std::shared_ptr<Instrument> MusicalStaff::getInstrument() {
    return instrument;
}

std::shared_ptr<const Instrument> MusicalStaff::getInstrument() const {
    return instrument;
}

void MusicalStaff::setInstrument(std::shared_ptr<Instrument> instrument) {
    this->instrument = instrument;
}

void MusicalStaff::addNote(const StaffNote& note) {
    notes.push_back(note);
}

const std::vector<StaffNote>& MusicalStaff::getNotes() const {
    return notes;
}

double MusicalStaff::getDurationInWholeNotes() const {
    double max_end = 0.0;
    for (const StaffNote& note : notes) {
        double end = note.getStart() + note.getNote().getDuration(); // Assuming getDuration() exists
        if (end > max_end) {
            max_end = end;
        }
    }
    return max_end;
}

void MusicalStaff::render(const TimeSignature& time_signature, const double tempo, const int samples_per_second, AudioTrack& track) const {
    
    double seconds_per_whole = (time_signature.getBeatValue() * 60.0) / tempo;
    track.setSamplesPerSecond(samples_per_second);
    track.setSeconds(seconds_per_whole * getDurationInWholeNotes());
    
    for (const StaffNote& note : notes) {
        AudioTrack temp_track;
        double freq = note.getNote().getFrequency();
        double dur_whole = note.getNote().getDuration();

        getInstrument()->generateSamples(freq, dur_whole * seconds_per_whole, samples_per_second, temp_track);
        
        track.addAt(temp_track, note.getStart() * seconds_per_whole);
    }
}

std::ostream& operator<<(std::ostream& os, const MusicalStaff& staff) {
    os << staff.toString();
    return os;
}
