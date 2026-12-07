#include "MusicalStaves.h"

MusicalStaff MusicalStaves::sInvalidStaff = MusicalStaff();

MusicalStaves::MusicalStaves() {}
MusicalStaves::~MusicalStaves() {}

void MusicalStaves::addStaff(const std::string& name, const MusicalStaff& staff) {
    mStaves[name] = staff;
}

MusicalStaff& MusicalStaves::getStaff(const std::string& name) {
    auto it = mStaves.find(name);
    if (it != mStaves.end()) {
        return it->second;
    }
    return sInvalidStaff;
}

const MusicalStaff& MusicalStaves::getStaff(const std::string& name) const {
    auto it = mStaves.find(name);
    if (it != mStaves.end()) {
        return it->second;
    }
    return sInvalidStaff;
}

unsigned int MusicalStaves::size() const {
    return mStaves.size();
}

MusicalStaves::iterator MusicalStaves::begin() {
    return mStaves.begin();
}
MusicalStaves::const_iterator MusicalStaves::begin() const {
    return mStaves.begin();
}
MusicalStaves::iterator MusicalStaves::end() {
    return mStaves.end();
}
MusicalStaves::const_iterator MusicalStaves::end() const {
    return mStaves.end();
}
