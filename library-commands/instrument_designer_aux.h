#ifndef INSTRUMENT_DESIGNER_AUX_H
#define INSTRUMENT_DESIGNER_AUX_H

#include "ApplicationData.h"
#include "menu_test_aux.h"
#include "SineWaveform.h"
#include "SquareWaveform.h"
#include "WaveformFactory.h"
#include "EnvelopeFactory.h"
#include "wav_file_creator_aux.h"
#include "instrument_test_aux.h"

void listWaveformsUI(ApplicationData& app_data);
void addWaveformUI(ApplicationData& app_data);
void editWaveformUI(ApplicationData& app_data);
void listEnvelopesUI(ApplicationData& app_data);
void addEnvelopeUI(ApplicationData& app_data);
void editEnvelopeUI(ApplicationData& app_data);
void listInstrumentsUI(ApplicationData& app_data);
void addInstrumentUI(ApplicationData& app_data);
void editInstrumentUI(ApplicationData& app_data);
void put_frequency_in_register(ApplicationData& app_data);
void recordInstrumentNoteUI(ApplicationData& app_data);
void config(ApplicationData& app_data);
void removeWaveformUI(ApplicationData& app);
int register_instrument_designer_commands(ApplicationData& app_data);
int instrument_designer(ApplicationData& app_data);

void configureAudioQualityUI(ApplicationData& app_data);
void configureTrackDurationUI(ApplicationData& app_data);
#endif
