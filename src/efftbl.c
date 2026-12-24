// efftbl.c -- the table of the effects: how to start each one, and how to run it

#include "common.h"

/*
================
initEffectDummy
================
*/
static EFFECT *initEffectDummy(EFFECT *pThis)
{
    return pThis;
}

/*
================
effectDummy

Ends the effect.
================
*/
static int effectDummy(EFFECT *pThis)
{
    pThis->iEffNo = 255;
}

EFFECTINITDATA EffectInitDataTable[] = {
    { initEffectDummy, effectDummy },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffectDummy, effectDummy },
    { initEffectDummy, effectDummy },
    { initEffectDummy, effectDummy },
    { initEffectDummy, effectDummy },
    { initEffectDummy, effectDummy },
    { initEffShad01, effShad01 },
    { initEffDeth01, effDeth01 },
    { initEffDeth01, effDeth01 },
    { initEffDeth01, effDeth01 },
    { initEffDeth01, effDeth01 },
    { initEffDeth01, effDeth01 },
    { initEffDeth01, effDeth01 },
    { initEffDeth01, effDeth01 },
    { initEffDeth01, effDeth01 },
    { initEffTenP01, effTenP01 },
    { initEffTenP01, effTenP01 },
    { initEffTenP01, effTenP01 },
    { initEffTenP01, effTenP01 },
    { initEffTenP01, effTenP01 },
    { initEffPint01, effPint01 },
    { initEffBExp01, effBExp01 },
    { initEffBExp01, effBExp01 },
    { initEffBExp01, effBExp01 },
    { initEffBExp01, effBExp01 },
    { initEffBExp01, effBExp01 },
    { initEffBExp01, effBExp01 },
    { initEffBExp01, effBExp01 },
    { initEffBExp01, effBExp01 },
    { initEffBPrt01, effBPrt01 },
    { initEffBPrt01, effBPrt01 },
    { initEffBPrt01, effBPrt01 },
    { initEffBPrt01, effBPrt01 },
    { initEffBPrt01, effBPrt01 },
    { initEffBPrt01, effBPrt01 },
    { initEffBPrt01, effBPrt01 },
    { initEffBPrt01, effBPrt01 },
    { initEffBrit01, effBrit01 },
    { initEffBrit02, effBrit02 },
    { initEffFire01, effFire01 },
    { initEffFire01, effFire01 },
    { initEffFire01, effFire01 },
    { initEffBRay01, effBRay01 },
    { initEffBRay02, effBRay02 },
    { initEffRain01, effRain01 },
    { initEffKrkg01, effKrkg01 },
    { initEffSmok01, effSmok01 },
    { initEffCros01, effCros01 },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffExp01, effExp01 },
    { initEffDeth01, effDeth01 },
    { initEffBrit03, effBrit03 }
};
