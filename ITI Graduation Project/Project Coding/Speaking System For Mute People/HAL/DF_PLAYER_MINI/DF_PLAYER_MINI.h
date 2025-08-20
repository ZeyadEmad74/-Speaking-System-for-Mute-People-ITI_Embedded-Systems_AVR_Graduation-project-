/*
 *  File Name: DF_PLAYER_MINI.h
 *  Created on: AUG 11, 2025
 *  Author: Sief Khalled
 *  Description: DF PLAYER MINI driver header file
 */
 
#ifndef DFPLAYER_H_
#define DFPLAYER_H_

#include "../../MCAL/UART/UART.h" // including UART communication protocol driver

extern const u8 setSource[8];

// reading commands to access certain stored records
extern const u8 playTrack1[8];
extern const u8 playTrack2[8];
extern const u8 playTrack3[8];
extern const u8 playTrack4[8];
extern const u8 playTrack5[8];
extern const u8 playTrack6[8];
extern const u8 playTrack7[8];
extern const u8 playTrack8[8];
extern const u8 playTrack9[8];
extern const u8 playTrack10[8];
extern const u8 playTrack11[8];
extern const u8 playTrack12[8];
extern const u8 playTrack13[8];

// text replacement the playing commands with simple readable text
#define Help_PLAY playTrack1
#define Ambulance_PLAY playTrack2
#define Toilet_PLAY playTrack3
#define  Hungry_PLAY playTrack4
#define  Thirsty_PLAY playTrack5
#define  Tired_PLAY playTrack6
#define  Water_PLAY playTrack7
#define  Yes_PLAY playTrack8
#define  No_PLAY playTrack9
#define  Hi_PLAY playTrack10
#define  Thanks_PLAY playTrack11
#define  Please_PLAY playTrack12
#define  Listen_PLAY playTrack13


// text replacement of speaker volume
#define vol 30

/* FUNCTIONS PROTOTYPES
===========================================================================================*/

// DFPLAYER function to play the needed record
void play_record(const u8 *command);

// DFPLAYER function to set the required record volume 0:30
void set_speaker_volume(u8 volume);

// DFPLAYER function to play the next record
void play_next_rec();

// DFPLAYER function to play the previous record
void play_prev_rec();

// DFPLAYER function to pause the current record
void rec_pause();

// DFPLAYER function to resume the currently playing record
void rec_resume();

// DFPLAYER function to stop the current record
void rec_stop();

#endif /* DFPLAYER_H_ */
