/**
 *	@file
 *	@brief uDraw GameTablet Expansion.
 */

 #include "udraw.h"
#include "wiiuse.h"
//  #include <stdio.h>  // for printf
 
 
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
    // printf("%X\n",data);

    /* when the stylus is not on the surface, the coordinates default to this */
    udraw->X = 0xFFF;
    udraw->Y = 0xFFF;
    /* Pressure is roughly 8 when not pressed*/
    udraw->P = 8;
    /*no button presses*/
    udraw->PU_BL_BU = 0b11111000;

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
    // get raw bytes
    udraw->XL       = msg[0];
    udraw->YL       = msg[1];
    udraw->XY_hi    = msg[2];
    udraw->PL       = msg[3];
    //byte 4 is nothing
    udraw->PU_BL_BU = msg[5];

    // construct usable values
    // pen location
    udraw->X = udraw->XL | ((udraw->XY_hi & 0x0F) << 8);
    udraw->Y = udraw->YL | ((udraw->XY_hi & 0xF0) << (8-4));  
    // pen pressure
    udraw->P = udraw->PL | ((udraw->PU_BL_BU & 0x04) << (8-2));
    // pen button 
    udraw->btns = udraw->PU_BL_BU & 0x03;
}

