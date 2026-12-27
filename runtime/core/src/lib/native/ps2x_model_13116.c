/* port 13116: MODEL VIEWER's item list (see ps2x_model_13116.h). Plain C. */
#include "ps2x_model_13116.h"
#include <stdlib.h>

typedef struct Ps2xModelItem13116
{
    const char *file;
    const char *label;
} Ps2xModelItem13116;

static const Ps2xModelItem13116 kItems13116[] = {
    {"ak47", "AK-47"},
    {"barstool", "BAR STOOL"},
    {"baton", "BATON"},
    {"bottle", "BOTTLE"},
    {"brokenpole", "BROKEN POLE"},
    {"brokenwood", "BROKEN WOOD"},
    {"butchersgreatsword", "BUTCHER'S GREAT SWORD"},
    {"butchersknife", "BUTCHER'S KNIFE"},
    {"crowbar", "CROWBAR"},
    {"curtainweights", "CURTAIN WEIGHTS"},
    {"cutthroatrazor", "CUT-THROAT RAZOR"},
    {"dripstand", "DRIP STAND"},
    {"filingcabinet", "FILING CABINET"},
    {"fireaxe", "FIRE AXE"},
    {"hammer", "HAMMER"},
    {"katana", "KATANA"},
    {"lamp", "LAMP"},
    {"lightstand", "LIGHT STAND"},
    {"m1911pistol", "M1911 PISTOL"},
    {"magnum", "MAGNUM"},
    {"meatcleaver", "MEAT CLEAVER"},
    {"meatgaff", "MEAT GAFF"},
    {"meathook", "MEAT HOOK"},
    {"monkeywrench", "MONKEY WRENCH"},
    {"necklace", "NECKLACE"},
    {"pitchfork", "PITCHFORK"},
    {"plasticcrate", "PLASTIC CRATE"},
    {"poker", "POKER"},
    {"poolcue", "POOL CUE"},
    {"rifle", "RIFLE"},
    {"scalpel", "SCALPEL"},
    {"screwdriver", "SCREWDRIVER"},
    {"shotgun", "SHOTGUN"},
    {"shovel", "SHOVEL"},
    {"spear", "SPEAR"},
    {"targetpistol", "TARGET PISTOL"},
    {"teslarifle", "TESLA RIFLE"},
    {"toaster", "TOASTER"},
    {"toolbox", "TOOLBOX"},
    {"tv", "TV"},
    {"typewriter", "TYPEWRITER"},
    {"ak47ammo", "AK-47 AMMO"},
    {"m1911pistolammo", "M1911 AMMO"},
    {"magnumammo", "MAGNUM AMMO"},
    {"rifleammo", "RIFLE AMMO"},
    {"shotgunammo", "SHOTGUN SHELLS"},
    {"targetpistolammo", "TARGET PISTOL AMMO"},
    {"ampoule", "AMPOULE"},
    {"energydrink", "ENERGY DRINK"},
    {"healthdrink", "HEALTH DRINK"},
    {"healthkit", "FIRST AID KIT"},
    {"lonelymoongauntlets", "LONELY MOON GAUNTLETS"},
    {"nvgs", "NIGHT VISION GOGGLES"},
    {"radio", "RADIO"},
    {"torch", "FLASHLIGHT"},
    {"key_ho_b_flaurosend", "KEY ITEM: B_FLAUROSEND"},
    {"key_ho_flauros1", "KEY ITEM: FLAUROS1"},
    {"key_ho_glasseyes", "KEY ITEM: GLASSEYES"},
    {"key_ho_goldenegg", "KEY ITEM: GOLDENEGG"},
    {"key_ho_heart", "KEY ITEM: HEART"},
    {"key_ho_intestine", "KEY ITEM: INTESTINE"},
    {"key_ho_key", "KEY ITEM: KEY"},
    {"key_ho_key2", "KEY ITEM: KEY2"},
    {"key_ho_liver", "KEY ITEM: LIVER"},
    {"key_ho_lungs", "KEY ITEM: LUNGS"},
    {"key_ho_stomach", "KEY ITEM: STOMACH"},
    {"key_mo_coin", "KEY ITEM: COIN"},
    {"key_mo_flauros4", "KEY ITEM: FLAUROS4"},
    {"key_mo_managersofficekey", "KEY ITEM: MANAGERSOFFICEKEY"},
    {"key_mo_present", "KEY ITEM: PRESENT"},
    {"key_mo_presentbroken", "KEY ITEM: PRESENTBROKEN"},
    {"key_mo_ring", "KEY ITEM: RING"},
    {"key_mo_room306key", "KEY ITEM: ROOM306KEY"},
    {"key_mo_room500key", "KEY ITEM: ROOM500KEY"},
    {"key_mo_themeroom912key", "KEY ITEM: THEMEROOM912KEY"},
    {"key_mo_themeroom913key", "KEY ITEM: THEMEROOM913KEY"},
    {"key_sa_basementkey", "KEY ITEM: BASEMENTKEY"},
    {"key_sa_ckey", "KEY ITEM: CKEY"},
    {"key_sa_doctorsofficekey", "KEY ITEM: DOCTORSOFFICEKEY"},
    {"key_sa_flauros2", "KEY ITEM: FLAUROS2"},
    {"key_sa_interviewarchiveskey", "KEY ITEM: INTERVIEWARCHIVESKEY"},
    {"key_sa_mommaskey", "KEY ITEM: MOMMASKEY"},
    {"key_th_bc", "KEY ITEM: BC"},
    {"key_th_flauros3", "KEY ITEM: FLAUROS3"},
    {"key_th_lb125", "KEY ITEM: LB125"},
    {"key_th_lb250", "KEY ITEM: LB250"},
    {"key_th_lb500", "KEY ITEM: LB500"},
    {"key_th_lb750", "KEY ITEM: LB750"},
    {"key_th_lever", "KEY ITEM: LEVER"},
    {"key_th_moon", "KEY ITEM: MOON"},
    {"key_th_so", "KEY ITEM: SO"},
    {"key_th_sun", "KEY ITEM: SUN"},
    {"key_to_bookstore", "KEY ITEM: BOOKSTORE"},
    {"key_to_lumberyard", "KEY ITEM: LUMBERYARD"},
    {"key_to_motel", "KEY ITEM: MOTEL"},
    {"key_to_theatreticket", "KEY ITEM: THEATRETICKET"},
    {"key_to_ufo", "KEY ITEM: UFO"},
};
static const int kCount13116 = (int)(sizeof kItems13116 / sizeof kItems13116[0]);
static int g_pick13116 = 0;

int ps2xModel13116On(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = getenv("PS2X_13116_OFF");
        on = !(e && e[0] == '1');
    }
    return on;
}
int ps2xModel13116Count(void) { return kCount13116; }
const char *ps2xModel13116File(int i) { return i >= 0 && i < kCount13116 ? kItems13116[i].file : ""; }
const char *ps2xModel13116Label(int i) { return i >= 0 && i < kCount13116 ? kItems13116[i].label : "OFF"; }
int ps2xModel13116Pick(void) { return g_pick13116; }
void ps2xModel13116Step(int dir)
{
    g_pick13116 = ((g_pick13116 + (dir < 0 ? -1 : 1)) % kCount13116 + kCount13116) % kCount13116;
}
