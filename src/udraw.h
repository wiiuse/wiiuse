/**
 *	@file
 *	@brief UDraw drawing Expansions.
 */

#ifndef UDRAW_H_INCLUDED
#define UDRAW_H_INCLUDED


#include "wiiuse_internal.h"

#ifdef __cplusplus 
extern "C" {
#endif

/** @defgroup internal_udraw Internal: UDraw GameTablet */
/** @{ */
int udraw_handshake(struct wiimote_t *wm, struct udraw_t *udraw, byte *data, unsigned short len);

void udraw_disconnected(struct udraw_t *udraw);

void udraw_event(struct udraw_t *udraw, byte *msg);
/** @} */

#ifdef __cplusplus
}
#endif

#endif 