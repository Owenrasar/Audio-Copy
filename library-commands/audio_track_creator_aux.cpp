#include "audio_track_creator_aux.h"
#include <iostream>
#include <vector>
#include <string>

void rampup_fill_audio_track(ApplicationData& app_data) {
    AudioTrack& track = app_data.getAudioTrack();
    int size = track.getSize();
    for (int i = 0; i < size; i++) {
        track.setValue(i,0.0 + (1.0 - 0.0) * i / (size-1.0));
    }
}

void rampdown_fill_audio_track(ApplicationData& app_data) {
   AudioTrack& track = app_data.getAudioTrack();
    int size = track.getSize();
    for (int i = 0; i < size; i++) {
        track.setValue(i,1.0+ (0.0 - 1.0) * i / (size - 0.0 - 1.0));
    }
}

void display_audio_track(ApplicationData& app_data) {
    AudioTrack& track = app_data.getAudioTrack();
    app_data.getOutputStream() << "\nsample_number,amplitude\n";
    for (unsigned int i = 0; i < track.getSize(); ++i) {
        app_data.getOutputStream() << i << "," << track.getValue(i) << "\n";
    }
}

void fill_audio_track(ApplicationData& app_data) {
    std::string choice = app_data.getString("Fill style: ");

    if (choice == "rampup") {
        rampup_fill_audio_track(app_data);
    } else if (choice == "rampdown") {
        rampdown_fill_audio_track(app_data);
    } else if (choice == "sine" || choice == "sawtooth" || choice == "reverse-sawtooth" || choice == "tangent"){
        app_data.setDoubleRegister(0, app_data.getDouble("Frequency: "));
        if (choice == "sine"){
            sine_fill_audio_track(app_data);
        } else if (choice == "sawtooth") {   
            sawtooth_fill_audio_track(app_data);
        } else if (choice == "reverse-sawtooth"){
            reverse_sawtooth_fill_audio_track(app_data);
        } else {
            tangent_fill_audio_track(app_data);
        }
    } else {
        app_data.getOutputStream() << "Fill style '" << choice << "' is not allowed.\n";
    }
}

int audio_track_creator(ApplicationData& app_data) {
    int samples_per_second = app_data.getInteger("Samples/Second: ");
    double seconds = app_data.getDouble("Seconds: ");
  
    AudioTrack& track = app_data.getAudioTrack();
    if (samples_per_second > 0 && seconds > 0) {
        track.setSize(samples_per_second,seconds);
        fill_audio_track(app_data);
        display_audio_track(app_data);
        return track.getSize();
    } else {
        app_data.getOutputStream() << "Positive values expected for samples per second and seconds.\n";
        return track.getSize();
    }
}

void sine_fill_audio_track(ApplicationData& app_data) {
    AudioTrack& track = app_data.getAudioTrack();
    unsigned int samples_per_second = track.getSamplesPerSecond();
    double frequency = app_data.getDoubleRegister(0);


    for (unsigned int i = 0; i < track.getSize(); ++i) {
        double angle = (6.28 * i * frequency) / samples_per_second;
        double amplitude = std::sin(angle);
        track.setValue(i, amplitude);
    }
}

void sawtooth_fill_audio_track(ApplicationData& app_data) {
    AudioTrack& track = app_data.getAudioTrack();
    unsigned int samples_per_second = track.getSamplesPerSecond();
    double frequency = app_data.getDoubleRegister(0);

    int cycle_size = samples_per_second/frequency;
    for (unsigned int i = 0; i < track.getSize(); i++) {
        double j = i % cycle_size; 
        double amplitude = -1.0 + (2.0 * j) / (cycle_size - 1); 
        track.setValue(i,amplitude);
    }
}

void reverse_sawtooth_fill_audio_track(ApplicationData& app_data) {
    AudioTrack& track = app_data.getAudioTrack();
    unsigned int samples_per_second = track.getSamplesPerSecond();
    double frequency = app_data.getDoubleRegister(0);

    int cycle_size = samples_per_second/frequency;
    for (unsigned int i = 0; i < track.getSize(); i++) {
        double j = i % cycle_size; 
        double amplitude = 1.0 - (2.0 * j) / (cycle_size - 1); 
        track.setValue(i,amplitude);
    }
}

void tangent_fill_audio_track(ApplicationData& app_data) {
    AudioTrack& track = app_data.getAudioTrack();
    unsigned int samples_per_second = track.getSamplesPerSecond();
    double frequency = app_data.getDoubleRegister(0);


    for (unsigned int i = 0; i < track.getSize(); ++i) {
        double angle = (6.28 * i * frequency) / samples_per_second;
        double amplitude = std::tan(angle);
        if (amplitude > 1.0){
            amplitude = 1.0;
        } else if (amplitude < -1.0) {
           amplitude = -1.0; 
        }
        track.setValue(i, amplitude);
    }
}