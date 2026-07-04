#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "player.h"
#include "gamerules.h"
#include "dual_wield.h"

class CDualMobileSwitchblade : public CDualWieldWeapon
{
public:
	int GetItemInfo( ItemInfo *p );

protected:
	const char *MainWeaponClassname( void ) const { return "weapon_switchblade"; }
	const char *OffWeaponClassname( void )  const { return "weapon_mobile"; }
};

LINK_ENTITY_TO_CLASS( weapon_dual_mobile_switchblade, CDualMobileSwitchblade )

int CDualMobileSwitchblade::GetItemInfo( ItemInfo *p )
{
	p->pszName = STRING( pev->classname );
	p->pszAmmo1 = NULL;
	p->iMaxAmmo1 = WEAPON_NOCLIP;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = WEAPON_NOCLIP;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 0;
	p->iPosition = 2;
	p->iId = WEAPON_DUAL_MOBILE_SWITCHBLADE;  // new id — add to the weapon id enum
	p->iFlags = ITEM_FLAG_SELECTONEMPTY | ITEM_FLAG_NOAUTOSWITCHTO;
	p->iWeight = SWITCHBLADE_WEIGHT + MOBILE_WEIGHT;
	return 1;
}