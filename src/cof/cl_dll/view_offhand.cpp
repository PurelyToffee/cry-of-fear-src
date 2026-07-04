#include "hud.h"
#include "cl_util.h"
#include "cl_entity.h"
#include "ref_params.h"
#include "com_model.h"
#include "entity_types.h"
#include "r_studioint.h"

#include "view_offhand.h"

cl_entity_t  g_OffhandEnt;
OffhandState g_offhandState;
cvar_t       *g_offhand_offset;

extern engine_studio_api_t IEngineStudio; // same extern view.cpp already uses

void Offhand_Init( void )
{
	memset( &g_OffhandEnt, 0, sizeof( g_OffhandEnt ) );
	memset( &g_offhandState, 0, sizeof( g_offhandState ) );

	g_offhand_offset = gEngfuncs.pfnRegisterVariable( "cl_offhand_offset", "6", 0 );
}

void Offhand_Clear( void )
{
	g_OffhandEnt.model = NULL;
	g_offhandState.model = 0;
}

void Offhand_SetModel( int modelIndex )
{
	if( modelIndex <= 0 )
	{
		Offhand_Clear();
		return;
	}

	g_offhandState.model = modelIndex;
	g_OffhandEnt.model = IEngineStudio.GetModelByIndex( modelIndex );
	g_OffhandEnt.curstate.modelindex = modelIndex;
	g_OffhandEnt.index = -1; // not a real networked edict
}

void Offhand_UpdateAndSubmit( struct ref_params_s *pparams, cl_entity_t *mainView )
{
	if( !g_OffhandEnt.model )
		return;

	VectorCopy( mainView->origin, g_OffhandEnt.origin );
	VectorCopy( mainView->angles, g_OffhandEnt.angles );

	//Commented out because it was adding an offset to the offhand model.
	//vec3_t fwd, right, up;
	//AngleVectors( g_OffhandEnt.angles, fwd, right, up );
	//VectorMA( g_OffhandEnt.origin, -g_offhand_offset->value, right, g_OffhandEnt.origin );

	VectorCopy( g_OffhandEnt.origin, g_OffhandEnt.curstate.origin );
    VectorCopy( g_OffhandEnt.origin, g_OffhandEnt.latched.prevorigin );
    VectorCopy( g_OffhandEnt.angles, g_OffhandEnt.curstate.angles );
    VectorCopy( g_OffhandEnt.angles, g_OffhandEnt.latched.prevangles );

	g_OffhandEnt.curstate.sequence = g_offhandState.sequence;
	g_OffhandEnt.curstate.frame    = g_offhandState.frame;
	g_OffhandEnt.curstate.body     = g_offhandState.body;
	g_OffhandEnt.curstate.animtime = g_offhandState.animStartTime;
	g_OffhandEnt.curstate.framerate = 1.0f;

	gEngfuncs.CL_CreateVisibleEntity( ET_NORMAL, &g_OffhandEnt );
}