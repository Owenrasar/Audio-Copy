#include "wav_file_creator_aux.h"
#include "multi_track_creator_aux.h"
#include <iostream>
#include <vector>
#include <string>

void multi_track_configure_audio_track_and_wav_file(ApplicationData& app_data) {
    configure_audio_track_and_wav_file(app_data);
    WAVFile& wav = app_data.getWAVFile();
    int num = app_data.getInteger("Number of channels: ");
    wav.setNumberOfChannels(num);
    
}


void multi_track_fill_channels(ApplicationData& app_data) {
    AudioTrack& track = app_data.getAudioTrack();
    WAVFile& wav = app_data.getWAVFile();
    std::vector<AudioTrack>& trackVector = app_data.getChannels();
    trackVector.resize(wav.getNumberOfChannels());
    for (int i = 0; i < app_data.getWAVFile().getNumberOfChannels(); i++) {
    app_data.getOutputStream() << "Channel " << i << "\n";
    fill_audio_track(app_data);
    trackVector[i] = track;
    }
    
}

int multi_track_creator(ApplicationData& app_data){
    multi_track_configure_audio_track_and_wav_file(app_data);
    int size = app_data.getAudioTrack().getSize();
    
    if (size > 0) {
        multi_track_fill_channels(app_data);
        save_wav_file(app_data);
    } else {
        app_data.getOutputStream() << "Positive values expected for samples per second and seconds.\n";
    }
    
    return size;
}