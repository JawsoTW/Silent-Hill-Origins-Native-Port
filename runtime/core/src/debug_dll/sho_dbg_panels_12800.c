/* port 12800: the in-game debugger's panels, in the order of its tabs (after Log). Each port that adds a panel adds
 * its install line here. */
#include "sho_dbg_12800.h"

void dbgInstallObjects12801(void); /* port 12801: Objects, Travis */
void dbgInstallWorld12802(void); /* port 12802: World */
void dbgInstallWatch12803(void); /* port 12803: Watch, Story switches */
void dbgInstallAnims12804(void); /* port 12804: Animations */
void dbgInstallSound12805(void); /* port 12805: Sound */
void dbgInstallRender12806(void); /* port 12806: Renderer */
void dbgInstallBug12807(void); /* port 12807: Bug */
void dbgInstallBreaks12808(void); /* port 12808: Breakpoints */

void dbgInstallPanels12800(void)
{
    dbgInstallObjects12801();
    dbgInstallWorld12802();
    dbgInstallWatch12803();
    dbgInstallAnims12804();
    dbgInstallSound12805();
    dbgInstallRender12806();
    dbgInstallBug12807();
    dbgInstallBreaks12808();
}
