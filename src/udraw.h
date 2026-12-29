/*
 *	wiiuse
 *
 *	Written By:
 *		spectaman20
 *      Email: < spectaman20 (--AT--) g m a i l [--DOT--] com >
 *
 *	Copyright 2026
 *
 *	Adapted from tatacon.h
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

#endif /* UDRAW_H_INCLUDED */
