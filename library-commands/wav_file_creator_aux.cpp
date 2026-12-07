#include "wav_file_creator_aux.h"
#include <iostream>
#include <vector>
#include <string>

void configure_audio_track_and_wav_file(ApplicationData& app_data) {
    int samples_per_second = app_data.getInteger("Samples/Second: ");
    double seconds = app_data.getDouble("Seconds: ");
    int bits_per_sample = app_data.getInteger("Bits/Sample[8,16,24,32]: ");
    AudioTrack& track = app_data.getAudioTrack();
    WAVFile& wav = app_data.getWAVFile();
    wav.setBitsPerSample(bits_per_sample);
    wav.setSamplesPerSecond(samples_per_second);
    track.setSamplesPerSecond(samples_per_second);
    track.setSeconds(seconds);
}


void fill_channels(ApplicationData& app_data) {
    AudioTrack& track = app_data.getAudioTrack();
    std::vector<AudioTrack>& trackVector = app_data.getChannels();
    trackVector.resize(2);
    app_data.getOutputStream() << "Left Channel\n";
    fill_audio_track(app_data);
    trackVector[0] = track;
    app_data.getOutputStream() << "Right Channel\n";
    fill_audio_track(app_data);
    trackVector[1] = track;
    
}

void save_wav_file(ApplicationData& app_data){
    std::string name = app_data.getString("WAV filename: ");
    app_data.getWAVFile().writeFile(name,app_data.getChannels());
}

int wav_file_creator(ApplicationData& app_data){
    configure_audio_track_and_wav_file(app_data);
    int size = app_data.getAudioTrack().getSize();
    
    if (size > 0) {
        fill_channels(app_data);
        save_wav_file(app_data);
    } else {
        app_data.getOutputStream() << "Positive values expected for samples per second and seconds.\n";
    }
    
    return size;
}


void configure_audio_track(ApplicationData& app_data) {
    int samples_per_second = app_data.getInteger("Samples/Second: ");
    double seconds = app_data.getDouble("Seconds: ");
  
    AudioTrack& track = app_data.getAudioTrack();
    if (samples_per_second > 0 && seconds > 0) {
        track.setSize(samples_per_second,seconds);
        
    }
}
