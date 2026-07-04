#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "player.h"
#include "gamerules.h"
#include "dual_wield.h"

void CDualWieldWeapon::Spawn( void )
{
	// Never picked up off the ground normally — given directly by a recipe
	// (mirroring COF_EquipMobileSwitchblade) once both real weapons are owned.
	Precache();
	m_iClip = WEAPON_NOCLIP;
	FallInit();
}

void CDualWieldWeapon::Precache( void )
{
	UTIL_PrecacheOther( MainWeaponClassname() );
	UTIL_PrecacheOther( OffWeaponClassname() );
}

int CDualWieldWeapon::AddToPlayer( CBasePlayer *pPlayer )
{
	return CBasePlayerWeapon::AddToPlayer( pPlayer );
}

BOOL CDualWieldWeapon::Deploy( void )
{
	m_pMainWeapon = (CBasePlayerWeapon*)m_pPlayer->GetNamedPlayerItem( MainWeaponClassname() );
	m_pOffWeapon  = (CBasePlayerWeapon*)m_pPlayer->GetNamedPlayerItem( OffWeaponClassname() );

#ifndef CLIENT_DLL
	char buf[128];
	sprintf( buf, "CDualWieldWeapon::Deploy main=%p off=%p\n", m_pMainWeapon, m_pOffWeapon );
	ClientPrint( m_pPlayer->pev, HUD_PRINTCENTER, buf );
#endif

	if( !m_pMainWeapon || !m_pOffWeapon )
		return FALSE;

	const BOOL ok = m_pMainWeapon->Deploy();   // untouched — writes pev->viewmodel as always

	m_pOffWeapon->m_fIsOffhand = true;
	m_pOffWeapon->Deploy();                    // SendWeaponAnim caught by the guard, harvested

#ifndef CLIENT_DLL
	m_pPlayer->SendOffhandWeaponMsg();
#endif
	return ok;
}

void CDualWieldWeapon::Holster( int skiplocal )
{
	if( m_pMainWeapon )
		m_pMainWeapon->Holster( skiplocal );

	if( m_pOffWeapon )
	{
		m_pOffWeapon->Holster( skiplocal );
		m_pOffWeapon->m_fIsOffhand = false;
	}

#ifndef CLIENT_DLL
	m_pPlayer->ClearOffhandWeapon();   // tells the client to stop drawing g_OffhandEnt
#endif
	m_pMainWeapon = NULL;
	m_pOffWeapon  = NULL;
}

void CDualWieldWeapon::ItemPostFrame( void )
{
	if( !m_pMainWeapon || !m_pOffWeapon )
		return;

	BOOL mainFired = FALSE;
	BOOL offFired  = FALSE;

	if( ( m_pPlayer->pev->button & IN_ATTACK ) &&
	    CanAttack( m_pMainWeapon->m_flNextPrimaryAttack, gpGlobals->time, m_pMainWeapon->UseDecrement() ) )
	{
		m_pMainWeapon->PrimaryAttack();
		m_pPlayer->pev->button &= ~IN_ATTACK;
		mainFired = TRUE;
	}

	if( ( m_pPlayer->pev->button & IN_ATTACK2 ) &&
	    CanAttack( m_pOffWeapon->m_flNextPrimaryAttack, gpGlobals->time, m_pOffWeapon->UseDecrement() ) )
	{
		m_pOffWeapon->PrimaryAttack();
		m_pPlayer->pev->button &= ~IN_ATTACK2;
		offFired = TRUE;
#ifndef CLIENT_DLL
		m_pPlayer->SendOffhandWeaponMsg();
#endif
	}

	if( !mainFired )
		m_pMainWeapon->WeaponIdle();

	if( !offFired )
	{
		m_pOffWeapon->WeaponIdle();
#ifndef CLIENT_DLL
		m_pPlayer->SendOffhandWeaponMsg();
#endif
	}
}

void CDualWieldWeapon::WeaponIdle( void )
{
	// both hands' idling is dispatched inline in ItemPostFrame above
}