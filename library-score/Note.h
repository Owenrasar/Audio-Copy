#ifndef NOTE_H
#define NOTE_H

#include <string>
#include <ostream>
#include <vector>
#include <sstream>
extern const double SIXTEENTH_NOTE;
extern const double EIGHTH_NOTE;
extern const double QUARTER_NOTE;
extern const double HALF_NOTE;
extern const double WHOLE_NOTE;

class Note {
    public:
        // Constructors
        Note();
        Note(const std::string& full_note);
        Note(const std::string& name, const double& duration);
        Note(const std::string& name, const std::string& duration_str);
    
        // Accessors
        const std::string& getName() const;
        const double& getDuration() const;
        double getFrequency() const;
    
        // Mutators
        void setName(const std::string& name);
        void setDuration(const double duration);
        void setDuration(const std::string& duration_str);
        void set(const std::string& full_note);

        std::string keyName() const;
        int octaveNumber() const;
        unsigned int findKeyPositionFlat() const;
        std::string relativeNoteNameFlat(unsigned int semitones) const;
    
    protected:
        void splitString(const std::string& full_note, std::string& name, std::string& duration);
    
    private:
        std::string m_name;
        double m_duration;

        };
    
    // Free function
    std::ostream& operator<<(std::ostream& output_stream, const Note& note);
    
    #endif // NOTE_H