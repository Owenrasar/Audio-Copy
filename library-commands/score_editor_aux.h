#ifndef SCORE_EDITOR_AUX_H
#define SCORE_EDITOR_AUX_H

#include "ApplicationData.h"
#include "WaveformFactory.h"
#include "EnvelopeFactory.h"
#include "menu_test_aux.h"
#include "ScoreReader.h"
#include "ScoreWriter.h"
#include "MusicalStaves.h"
#include "WavWriter.h"
#include "Note.h"
#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <sstream>

void listScoreWaveformsUI(ApplicationData& app_data);
void addScoreWaveformUI(ApplicationData& app_data);
void editScoreWaveformUI(ApplicationData& app_data);
int register_score_editor_commands(ApplicationData& app_data);
int score_editor(ApplicationData& app_data);

void readScoreUI(ApplicationData& app);
void listScoreEnvelopesUI(ApplicationData& app);
void addScoreEnvelopeUI(ApplicationData& app);
void editScoreEnvelopeUI(ApplicationData& app);

void writeScoreUI(ApplicationData& app);
void listScoreInstrumentsUI(ApplicationData& app); 
void addScoreInstrumentUI(ApplicationData& app);
void editScoreInstrumentUI(ApplicationData& app);

void setScoreTimeSignatureUI(ApplicationData& app);
void setScoreTempoUI(ApplicationData& app);

void setStaffInstrumentUI(ApplicationData& app);
void listScoreStavesUI(ApplicationData& app);
void addStaffUI(ApplicationData& app);
void showStaffUI(ApplicationData& app);
void addStaffNoteUI(ApplicationData& app);
void renderScoreUI(ApplicationData& app);

void addStaffNoteRunUI(ApplicationData& app);

void buildScoreInstrumentFromWaveformAndEnvelopePair(ApplicationData& app, std::shared_ptr<Waveform> w, std::shared_ptr<Envelope> e);

void buildScoreAllPossibleInstrumentsUI(ApplicationData& app);
#endif