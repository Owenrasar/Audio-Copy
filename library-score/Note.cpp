

#include "Note.h"
#include "Frequency.h"
#include <cctype>
#include <unordered_map>

// Constants
const double SIXTEENTH_NOTE = 0.125 / 2.0;
const double EIGHTH_NOTE = 0.125;
const double QUARTER_NOTE = 0.25;
const double HALF_NOTE = 0.50;
const double WHOLE_NOTE = 1.00;
static const std::vector<std::string> g_names_flat = {"C", "Db", "D", "Eb", "E", "F", "Gb", "G", "Ab", "A", "Bb", "B"};

Note::Note() : m_name(""), m_duration(0.0) {}

Note::Note(const std::string& full_note) : m_name(""), m_duration(0.0) {
    set(full_note);
}

Note::Note(const std::string& name, const double& duration) : m_name(""), m_duration(0.0) {
    setName(name);
    setDuration(duration);
}

Note::Note(const std::string& name, const std::string& duration_str) : m_name(""), m_duration(0.0) {
    setName(name);
    setDuration(duration_str);
}

const std::string& Note::getName() const {
    return m_name;
}

const double& Note::getDuration() const {
    return m_duration;
}

double Note::getFrequency() const {
    return Frequency::getFrequency(m_name);
}

void Note::setName(const std::string& name) {
    if (Frequency::getFrequency(name) != 0.0) {
        m_name = name;
    }
}

void Note::setDuration(const double duration) {
    if (duration > 0.0) {
        m_duration = duration;
    }
}

void Note::setDuration(const std::string& duration_str) {
    if (duration_str.empty() || duration_str.length() > 2)
        return;

    static const std::unordered_map<char, double> base_durations = {
        {'w', WHOLE_NOTE}, {'h', HALF_NOTE}, {'q', QUARTER_NOTE},
        {'e', EIGHTH_NOTE}, {'s', SIXTEENTH_NOTE}
    };

    char base = duration_str[0];
    double base_val = base_durations.count(base) ? base_durations.at(base) : 0.0;

    if (base_val == 0.0) return;

    if (duration_str.length() == 1) {
        m_duration = base_val;
    } else {
        char modifier = duration_str[1];
        if (modifier == '.') {
            m_duration = base_val * 1.5;
        } else if (modifier == 't') {
            m_duration = base_val / 3.0;
        }
    }
}

void Note::set(const std::string& full_note) {
    std::string name, duration;
    splitString(full_note, name, duration);
    setName(name);
    setDuration(duration);
}

void Note::splitString(const std::string& full_note, std::string& name, std::string& duration) {
    if (full_note.empty()) {
        name = "";
        duration = "";
        return;
    }

    size_t duration_len = 1;
    if (full_note.length() >= 2) {
        char second = full_note[1];
        if (second == 't' || second == '.') {
            duration_len = 2;
        }
    }

    duration = full_note.substr(0, duration_len);
    name = full_note.substr(duration_len);
}

std::ostream& operator<<(std::ostream& output_stream, const Note& note) {
    output_stream << note.getDuration() << " " << note.getName()
                  << "(" << note.getFrequency() << ")";
    return output_stream;
}
std::string Note::keyName() const {
    return getName().substr(0, getName().size() - 1);
}

int Note::octaveNumber() const {
    return getName().back() - '0';
}

unsigned int Note::findKeyPositionFlat() const {
    std::string key = keyName();
    for (unsigned int i = 0; i < g_names_flat.size(); ++i) {
        if (g_names_flat[i] == key) {
            return i;
        }
    }
    return g_names_flat.size() + 1;
}

std::string Note::relativeNoteNameFlat(unsigned int semitones) const {
    int currentPos = findKeyPositionFlat();

    int currentOctave = octaveNumber();
    int newPos = currentPos + semitones;
    int newOctave = currentOctave + (newPos / g_names_flat.size());
    newPos = newPos % g_names_flat.size();

    std::ostringstream out;
    out << g_names_flat[newPos] << newOctave;
    return out.str();
}