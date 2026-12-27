/**
 *	@file
 *	@brief uDraw GameTablet Expansion.
 */

 #include "udraw.h"
#include "wiiuse.h"
 #include <stdio.h>  // for printf
 
 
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
    printf("%X",data);

    /* when the stylus is not on the surface, the coordinates default to this */
    udraw->X = 0xFFF;
    udraw->Y = 0xFFF;
    udraw->P = 8;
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
void udraw_event(struct udraw_t *wb, byte *msg){
    // TODO: get things
}