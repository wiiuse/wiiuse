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
/** @defgroup internal_udraw Internal: UDraw Drawing Tablet */
/** @{ */
    int udraw_handshake(struct wiimote_t *wm, struct udraw_t *udraw, byte *data, unsigned short len);

/** @} */
#ifdef __cplusplus
}
#endif
#endif