#pragma once
#if !defined( DUAL_WIELD_H )
#define DUAL_WIELD_H

// Generic base for a "borrow two already-owned weapons" dual-wield item.
// Subclasses only need to name the pair; ammo/state stays on the real
// weapon_xxx instances the whole time, this class never owns them.
class CDualWieldWeapon : public CBasePlayerWeapon
{
public:
	void Spawn( void );
	void Precache( void );
	int  AddToPlayer( CBasePlayer *pPlayer );

	BOOL Deploy( void );
	void Holster( int skiplocal = 0 );
	void ItemPostFrame( void );
	void WeaponIdle( void );

protected:
	virtual const char *MainWeaponClassname( void ) const = 0; // right hand — drives pev->viewmodel normally
	virtual const char *OffWeaponClassname( void )  const = 0; // left hand — drives the offhand render channel

	CBasePlayerWeapon *m_pMainWeapon;
	CBasePlayerWeapon *m_pOffWeapon;
};

#endif // DUAL_WIELD_H