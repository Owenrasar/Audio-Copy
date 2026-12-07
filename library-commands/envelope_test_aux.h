#ifndef ENVELOPE_TEST_AUX_H
#define ENVELOPE_TEST_AUX_H

#include "ApplicationData.h"
#include "audio_track_creator_aux.h"
#include "wav_file_creator_aux.h"
#include "AudioTrack.h"
#include "Envelope.h"
#include "ADSREnvelope.h"
#include "ADEnvelope.h"

void fill_audio_track_with_envelope(ApplicationData& app_data);
int envelope_test(ApplicationData& app_data);

#endif