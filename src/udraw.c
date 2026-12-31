/*
 *	wiiuse
 *
 *	Written By:
 *		spectaman20
 *      Email: < spectaman20 (--AT--) g m a i l [--DOT--] com >
 *
 *	Copyright 2026
 *
 *	Adapted from tatacon.c
 *
 *	Written By:
 *		Michael Laforest	< para >
 *		Email: < thepara (--AT--) g m a i l [--DOT--] com >
 *
 *	Copyright 2006-2007
 *
 *	Mac fields based on wiic_structs.h from WiiC, written By:
 *		Gabriele Randelli
 *		Email: < randelli (--AT--) dis [--DOT--] uniroma1 [--DOT--] it >
 *
 *	Copyright 2010
 *
 *	This file is part of wiiuse.
 *
 *	This program is free software; you can redistribute it and/or modify
 *	it under the terms of the GNU General Public License as published by
 *	the Free Software Foundation; either version 3 of the License, or
 *	(at your option) any later version.
 *
 *	This program is distributed in the hope that it will be useful,
 *	but WITHOUT ANY WARRANTY; without even the implied warranty of
 *	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *	GNU General Public License for more details.
 *
 *	You should have received a copy of the GNU General Public License
 *	along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 *	$Header$
 *
 */

/**
 *	@file
 *	@brief uDraw GameTablet Expansion.
 */

#include "udraw.h"
#include "wiiuse.h"
#include <string.h> /* for memset */
 
 
 /**
  *	@brief Handle the handshake data from the uDraw tablet.
  *
  *	@param udraw	A pointer to a udraw_t structure.
  *	@param data		The data read in from the device.
  *	@param len		The length of the data block, in bytes.
  *
  *	@return	Returns 1 if handshake was successful.
  */
int udraw_handshake(struct wiimote_t *wm, struct udraw_t *udraw, byte *data, unsigned short len){

    /* when the stylus is not on the surface, the coordinates default to 4095 */
    udraw->x = UDRAW_PEN_OUTSIDE;
    udraw->y = UDRAW_PEN_OUTSIDE;
    /* Pressure is roughly 8 when not pressed*/
    udraw->pressure = UDRAW_PRESSURE_NONE;

    /* buttons are 1 when not pressed. */
    udraw->btns = UDRAW_BUTTON_ALL;
    /* handshake done */
    wm->exp.type = EXP_UDRAW;

#ifdef WIIUSE_WIN32
    wm->timeout = WIIMOTE_DEFAULT_TIMEOUT;
#endif

    return 1;
}
/**
 *	@brief The udraw tablet disconnected.
 *
 *	@param udraw    A pointer to a udraw_t structure.
 */
void udraw_disconnected(struct udraw_t *udraw) { 
    memset(udraw, 0, sizeof(struct udraw_t)); 
}


/**
 *	@brief Handle udraw event.
 *
 *	@param udraw	A pointer to a udraw_t structure.
 *	@param msg		The message specified in the event packet.
 */
void udraw_event(struct udraw_t *udraw, byte *msg){
    /* get raw bytes */
    uint8_t x_lower_byte                = msg[0];
    uint8_t y_lower_byte                = msg[1];
    uint8_t y_x_upper_bytes             = msg[2];
    uint8_t pressure_lower_byte         = msg[3];
    /* byte 4 has nothing */
    uint8_t pressure_bit_and_buttons    = msg[5];

    /* construct usable values */
    /* pen location */
    udraw->x = x_lower_byte  | ((y_x_upper_bytes & 0x0F) << 8);
    udraw->y = y_lower_byte | ((y_x_upper_bytes & 0xF0) << (8-4));  
    /* pen pressure */
    udraw->pressure = (pressure_lower_byte | ((pressure_bit_and_buttons & 0x04) << (8-2)));
    /* pen buttons */
    udraw->btns = (~pressure_bit_and_buttons) & UDRAW_BUTTON_ALL;

}

