#include "ApplicationData.h"
#include <string>
#include <iostream>
#include <sstream>

#include "AudioTrack.h"
#include "WAVFile.h"

ApplicationData::ApplicationData(std::istream& input_stream, std::ostream& output_stream) 
  : mInputStream(input_stream), mOutputStream(output_stream), wavFile(1, 8) {  
  audioTrack = AudioTrack();
  doubleRegisters.resize(5,0.0);
  trackVect.resize(0);
  done = false;
}

int ApplicationData::getInteger(const std::string& prompt) {
  int value{};
  promptUser(prompt);
  mInputStream >> value;
  return value;
}

double ApplicationData::getDouble(const std::string& prompt) {
  double value{};
  promptUser(prompt);
  mInputStream >> value;
  return value;
}

std::string ApplicationData::getString(const std::string& prompt) {
  std::string value;
  promptUser(prompt);
  mInputStream >> value;
  return value;
}

void ApplicationData::promptUser(const std::string& prompt) {
  mOutputStream << prompt;
}

std::istream& ApplicationData::getInputStream() {
  return mInputStream;
}
std::ostream& ApplicationData::getOutputStream() {
  return mOutputStream;
}


AudioTrack& ApplicationData::getAudioTrack() {
    return audioTrack;
}


const AudioTrack& ApplicationData::getAudioTrack() const {
    return audioTrack;
}

double ApplicationData::getDoubleRegister(const unsigned int position) const {
  if (position<0 || position >= doubleRegisters.size()){
    return -INFINITY;
  }
  return doubleRegisters[position];
}

void ApplicationData::setDoubleRegister(const unsigned int position, const double value) {
  if (!(position<0 || position >= doubleRegisters.size())){
    doubleRegisters[position] = value;
  }
}

  WAVFile& ApplicationData::getWAVFile(){
    return wavFile;
  }

  const WAVFile& ApplicationData::getWAVFile() const {
    return wavFile;
  }

  std::vector<AudioTrack>& ApplicationData::getChannels() {
    return trackVect;
  }

  const std::vector<AudioTrack>& ApplicationData::getChannels() const{
    return trackVect;
  }

  void ApplicationData::addAction(const ActionFunctionData& action) { 
        
    menu.addAction(action);
  }

  void ApplicationData::setDone(bool done) {
      this->done = done;
  }

  void ApplicationData::printActionHelp() {
      menu.printActionHelp(mOutputStream);
  }

  void ApplicationData::clearToEOL() {
      mInputStream.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

  void ApplicationData::takeAction(const std::string& choice) { 
        
    if (!choice.empty() && choice[0] == '#') {
        clearToEOL(); 
        return;
    }

    if (menu.actionExists(choice)) {
        menu.getAction(choice).getFunction()(*this);
    } else {
        mOutputStream << "Unknown action '" << choice << "'. Use 'help' for a list of valid actions\n";
        clearToEOL(); 
    }
  }

  void ApplicationData::mainLoop() {
     while (mInputStream.good() && !done) {
        std::string choice = getString("Choice? ");
        takeAction(choice);

        std::stringstream temp_stream;
   
    }
  }
  
  Waveforms& ApplicationData::getWaveforms() {
    return forms;
  }

const Waveforms& ApplicationData::getWaveforms() const {
    return forms;
  }

Envelopes& ApplicationData::getEnvelopes() {
    return loops;
  }

const Envelopes& ApplicationData::getEnvelopes() const {
    return loops;
  }

  Instrumentarium& ApplicationData::getInstrumentarium() {
    return arium;
  }

const Instrumentarium& ApplicationData::getInstrumentarium() const {
    return arium;
  }

const MusicalScore& ApplicationData::getScore() const {
    return score;
}

MusicalScore& ApplicationData::getScore() {
    return score;
}

