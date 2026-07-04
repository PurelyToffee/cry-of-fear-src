#pragma once
#if !defined( VIEW_OFFHAND_H )
#define VIEW_OFFHAND_H

#include "cl_entity.h"

// Offhand weapon render state, populated by the (not-yet-written) OffWeapon
// usermessage handler.
struct OffhandState
{
	int model;      // client-side precached model index
	int sequence;
	int frame;
	int body;
	float animStartTime;
};

extern cl_entity_t  g_OffhandEnt;
extern OffhandState g_offhandState;
extern cvar_t       *g_offhand_offset;

void Offhand_Init( void );                 // call once from V_Init
void Offhand_UpdateAndSubmit( struct ref_params_s *pparams, cl_entity_t *mainView );
void Offhand_SetModel( int modelIndex );   // call from the OffWeapon message handler
void Offhand_Clear( void );                // call on holster/death/disconnect

#endif // VIEW_OFFHAND_H