/*
 *  File Name: DF_PLAYER_MINI.c
 *  Created on: AUG 11, 2025
 *  Author: Sief Khalled
 *  Description: DF PLAYER MINI driver source file
 */
 
#include "DF_PLAYER_MINI.h"
#include <util/delay.h>

// decalring the source command to read records from the SD card
const u8 setSource[8] = {0x7E, 0xFF, 0x06, 0x09, 0x00, 0x00, 0x02, 0xEF};

// declaring command to access certain record
const u8 playTrack1[8] = {0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x01, 0xEF};
const u8 playTrack2[8] = {0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x02, 0xEF};
const u8 playTrack3[8] = {0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x03, 0xEF};
const u8 playTrack4[8] = {0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x04, 0xEF};
const u8 playTrack5[8] = {0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x05, 0xEF};
const u8 playTrack6[8] = {0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x06, 0xEF};
const u8 playTrack7[8] = {0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x07, 0xEF};
const u8 playTrack8[8] = {0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x08, 0xEF};
const u8 playTrack9[8] = {0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x09, 0xEF};
const u8 playTrack10[8] = {0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x0A, 0xEF};
const u8 playTrack11[8] = {0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x0B, 0xEF};
const u8 playTrack12[8] = {0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x0C, 0xEF};
const u8 playTrack13[8] = {0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x0D, 0xEF};


/* FUNCTIONS IMPLEMENTATIONS
===========================================================================================*/

// DFPLAYER function body to play the required record
void play_record(const u8 *command)
{
    // Send Set Source
    for (u8 i = 0; i < 8; i++)
        UART_sendByte(setSource[i]);

    _delay_ms(50);

    // Send play command
    for (u8 i = 0; i < 8; i++)
        UART_sendByte(command[i]);

    _delay_ms(200);
}


// DFPLAYER function to set speaker Volume level (0 to 30).
void set_speaker_volume(u8 volume)
{
    // Command to set volume: 0x06 is the volume set command
    u8 cmd[] = {0x7E, 0xFF, 0x06, 0x06, 0x00, 0x00, volume, 0xEF};

    // Send the command byte-by-byte over UART
    for (u8 i = 0; i < 8; i++)
        UART_sendByte(cmd[i]);

    _delay_ms(1500);
}


// Play the next record to the recently accessed
void play_next_rec()
{
    // Command 0x01 tells DFPlayer to go to the next track
    u8 cmd[] = {0x7E, 0xFF, 0x06, 0x01, 0x00, 0x00, 0x00, 0xEF};

    // Send command to DFPlayer
    for (u8 i = 0; i < 8; i++)
        UART_sendByte(cmd[i]);

    _delay_ms(1500);
}


// Play the previous record to the recently accessed
void play_prev_rec()
{
    // Command 0x02 tells DFPlayer to go to the previous track
    u8 cmd[] = {0x7E, 0xFF, 0x06, 0x02, 0x00, 0x00, 0x00, 0xEF};

    // Send command to DFPlayer
    for (u8 i = 0; i < 8; i++)
        UART_sendByte(cmd[i]);

    _delay_ms(1500);
}


// Pause the currently playing record
void rec_pause()
{
    // Command 0x0E pauses the playback
    u8 cmd[] = {0x7E, 0xFF, 0x06, 0x0E, 0x00, 0x00, 0x00, 0xEF};

    // Send pause command
    for (u8 i = 0; i < 8; i++)
        UART_sendByte(cmd[i]);

    _delay_ms(1500);
}


// Resume the current paused record
void rec_resume()
{
    // Command 0x0D resumes playback
    u8 cmd[] = {0x7E, 0xFF, 0x06, 0x0D, 0x00, 0x00, 0x00, 0xEF};

    // Send resume command
    for (u8 i = 0; i < 8; i++)
        UART_sendByte(cmd[i]);

    _delay_ms(1500);
}


// Stop the currently playing record
void rec_stop()
{
    // Command 0x16 stops playback
    u8 cmd[] = {0x7E, 0xFF, 0x06, 0x16, 0x00, 0x00, 0x00, 0xEF};

    // Send stop command
    for (u8 i = 0; i < 8; i++)
        UART_sendByte(cmd[i]);

    _delay_ms(1500);
}
