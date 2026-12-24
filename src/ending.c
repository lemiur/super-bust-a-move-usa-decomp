// ending.c -- the ending: the characters, and the staff roll

#include "common.h"

// The original's own names, from the debug info
enum {
    __touten = 1, __kuten, __camma, __period, __ten, __coron, __hatena = 8, __bikkuri, __bou = 27, __slash = 30,
    __nami = 32, __sq = 38, __dq = 40, __kakkom0, __kakkom1, __kakkok0 = 53, __kakkok1, __and = 84, __at = 86,
    __hosi = 89, __onpu = 94, __1 = 96, __2, __3, __4, __5, __6, __7, __8, __9, __0, __A = 112, __B, __C, __D, __E,
    __F, __G, __H, __I, __J, __K, __L, __M, __N, __O, __P, __Q, __R, __S, __T, __U, __V, __W, __X, __Y, __Z,
    __a = 144, __b, __c, __d, __e, __f, __g, __h, __i, __j, __k, __l, __m, __n, __o, __p, __q, __r, __s, __t, __u,
    __v, __w, __x, __y, __z, __XA = 256, ___A, __XI, ___I, __XU, ___U, __XE, ___E, __XO, ___O, __KA, __GA, __KI,
    __GI, __KU, __GU, __KE, __GE, __KO, __GO, __SA, __ZA, __SI, __ZI, __SU, __ZU, __SE, __ZE, __SO, __ZO, __TA,
    __DA, __TI, __DI, __XTU, __TU, __DU, __TE, __DE, __TO, __DO, __NA, __NI, __NU, __NE, __NO, __HA, __BA, __PA,
    __HI, __BI, __PI, __HU, __BU, __PU, __HE, __BE, __PE, __HO, __BO, __PO, __MA, __MI, __MU, __ME, __MO, __XYA,
    __YA, __XYU, __YU, __XYO, __YO, __RA, __RI, __RU, __RE, __RO, __XWA, __WA, __WI, __WE, __WO, __NN, __xa = 352,
    ___a, __xi, ___i, __xu, ___u, __xe, ___e, __xo, ___o, __ka, __ga, __ki, __gi, __ku, __gu, __ke, __ge, __ko,
    __go, __sa, __za, __si, __zi, __su, __zu, __se, __ze, __so, __zo, __ta, __da, __ti, __di, __xtu, __tu, __du,
    __te, __de, __to, __do, __na, __ni, __nu, __ne, __no, __ha, __ba, __pa, __hi, __bi, __pi, __hu, __bu, __pu,
    __he, __be, __pe, __ho, __bo, __po, __ma, __mi, __mu, __me, __mo, __xya, __ya, __xyu, __yu, __xyo, __yo, __ra,
    __ri, __ru, __re, __ro, __xwa, __wa, __wi, __we, __wo, __nn, __va, __xka, __xke
};

static TEXDEFENV edTexDefEnv = {
    { 7, 1, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 1, 7, 0, 0, 0, 0, 1, 2, 0 }, 71,
    { 0, 0, 0, 0, 0, 0, 0 }, 8, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 20, { 0, 1, 0, 1, 0, 0, 0 }, 66, { 0, 0 }, 74,
    { 0, 0, 0, 0, 0, 0 }, 59, { 0, 0 }, 73
};
static const unsigned long tex1Reg[][4] __attribute__((aligned(16))) = {
    { 0x1000000000008001L, 14, 0, 20 },
    { 0x1000000000008001L, 14, 32, 20 }
};
static const unsigned long testReg[][4] __attribute__((aligned(16))) = {
    { 0x1000000000008001L, 0xE, 0x5000F, 0x47 },
    { 0x1000000000008001L, 0xE, 0x3200F, 0x47 },
    { 0x1000000000008001L, 0xE, 0x3000F, 0x47 }
};
static const short pCharacterDesign[] = {
    __C, __H, __A, __R, __A, __C, __T, __E, __R, 0, __D, __E, __S, __I, __G, __N, -1
};
static const short pAndDirection[] = { __and, 0, __D, __I, __R, __E, __C, __T, __I, __O, __N, -1 };
static const short pProgram[] = { __P, __R, __O, __G, __R, __A, __M, -1 };
static const short pGameDesign[] = { __G, __A, __M, __E, 0, __D, __E, __S, __I, __G, __N, -1 };
static const short pSound[] = { __S, __O, __U, __N, __D, -1 };
static const short pManualDesign[] = { __s, __o, __f, __t, __w, __a, __r, __e, 0, __m, __a, __n, __u, __a, __l, -1 };
static const short pPublicity[] = { __P, __U, __B, __L, __I, __C, __I, __T, __Y, -1 };
static const short pGameProduce[] = { __G, __A, __M, __E, 0, __P, __R, __O, __D, __U, __C, __E, -1 };
static const short pCast[] = { __C, __A, __S, __T, -1 };
static const short pCasting[] = { __C, __A, __S, __T, __I, __N, __G, -1 };
static const short pSpecialThanks[] = { __S, __P, __E, __C, __I, __A, __L, 0, __T, __H, __A, __N, __K, __S, -1 };
static const short pGameDirection[] = { __G, __A, __M, __E, 0, __D, __I, __R, __E, __C, __T, __I, __O, __N, -1 };
static const short pAndGameDesign[] = { __and, 0, __G, __A, __M, __E, 0, __D, __E, __S, __I, __G, __N, -1 };
static const short pThanksFor[] = { __T, __H, __A, __N, __K, __S, 0, __F, __R, __O, __M, -1 };
static const short pAllCpStaff[] = { __A, __L, __L, 0, __T, __H, __E, 0, __C, __P, 0, __S, __T, __A, __F, __F, -1 };
static const short pAnd[] = { __A, __N, __D, -1 };
static const short p_PuzzleBobble_[] = {
    __T, __O, 0, __A, __L, __L, 0, __S, __u, __p, __e, __r, 0, __B, __u, __s, __t, __bou, __A, __bou, __M, __o, __v,
    __e, -1
};
static const short pFan[] = { __F, __A, __N, __S, -1 };
static const short pSakamoto[] = { __Y, __u, __j, __i, 0, __S, __a, __k, __a, __m, __o, __t, __o, -1 };
static const short pKasuga[] = { __H, __A, __R, __U, __M, __I, __period, __K, -1 };
static const short pTakanashi[] = {
    __M, __i, __t, __s, __u, __h, __i, __r, __o, 0, __T, __a, __k, __a, __n, __a, __s, __h, __i, -1
};
static const short pMaekawa[] = { __H, __i, __r, __o, __y, __u, __k, __i, 0, __M, __a, __e, __k, __a, __w, __a, -1 };
static const short pKikuchi[] = { __H, __i, __r, __o, __m, __i, 0, __K, __i, __k, __u, __c, __h, __i, -1 };
static const short pFujimoto[] = {
    __K, __a, __z, __u, __h, __i, __r, __o, 0, __F, __u, __j, __i, __m, __o, __t, __o, -1
};
static const short pTokutomi[] = { __M, __i, __d, __o, __r, __i, 0, __T, __o, __k, __u, __t, __o, __m, __i, -1 };
static const short pKousokabe[] = {
    __Y, __a, __s, __u, __n, __o, __b, __u, 0, __K, __o, __u, __s, __o, __k, __a, __b, __e, -1
};
static const short pKagawa[] = { __T, __o, __m, __o, __h, __i, __r, __o, 0, __K, __a, __g, __a, __w, __a, -1 };
static const short pDuraemon[] = { __D, __u, __r, __a, __bou, __e, __m, __o, __n, -1 };
static const short pDenbo[] = { __D, __E, __N, __bou, __B, __O, __U, -1 };
static const short pArai[] = { __K, __u, __m, __i, 0, __A, __r, __a, __i, -1 };
static const short pSayoko[] = {
    __S, __a, __y, __o, __k, __o, 0, 0, 0, 0, 0, 0, 0, __kakkom0, __Z, __U, __N, __T, __A, __T, __A, __kakkom1, -1
};
static const short pNakanishi[] = {
    __M, __U, __bou, __N, __A, __K, __A, __N, __I, __S, __H, __I, 0, __kakkom0, __Z, __U, __N, __T, __A, __T, __A,
    __kakkom1, -1
};
static const short pSoundWave[] = { __S, __O, __U, __N, __D, 0, __W, __A, __V, __E, -1 };
static const short pMogami[] = { __M, __i, __z, __u, __k, __o, 0, __M, __o, __g, __a, __m, __i, -1 };
static const short pTakahashi[] = {
    __Y, __o, __s, __h, __i, __y, __u, __k, __i, 0, __T, __a, __k, __a, __n, __a, __s, __h, __i, -1
};
static const short pKugimiya[] = {
    __Y, __o, __u, __i, __c, __h, __i, __r, __o, __u, 0, __K, __u, __g, __i, __m, __i, __y, __a, -1
};
static const short pYokouchi[] = { __T, __a, __k, __a, __s, __h, __i, 0, __Y, __o, __k, __o, __u, __c, __h, __i, -1 };
static const short pMiu[] = { __M, __i, __u, 0, __N, __a, __g, __a, __t, __a, -1 };
static const short pArata[] = { __Y, __a, __s, __u, __a, __k, __i, 0, __A, __r, __a, __t, __a, -1 };
static const short pTutiya[] = {
    __T, __a, __k, __a, __y, __u, __k, __i, 0, __T, __s, __u, __c, __h, __i, __y, __a, -1
};
static const short pBucho[] = { __Y, __o, __s, __h, __i, __h, __i, __r, __o, 0, __S, __u, __z, __u, __k, __i, -1 };
static const short pNagata[] = { __Y, __o, __s, __h, __i, __h, __i, __s, __a, 0, __N, __a, __g, __a, __t, __a, -1 };
static const short pNagaoka[] = { __S, __h, __o, __u, __z, __o, __u, 0, __N, __a, __g, __a, __o, __k, __a, -1 };
static const short pKumai[] = { __M, __o, __t, __o, __k, __o, 0, __K, __u, __m, __a, __i, -1 };
static const short pSugawara[] = { __S, __a, __c, __h, __i, __k, __o, 0, __S, __u, __g, __a, __w, __a, __r, __a, -1 };
static const short pSuzuki[] = { __T, __a, __k, __u, __m, __a, 0, __S, __u, __z, __u, __k, __i, -1 };
static const short pHalf[] = { __H, __A, __L, __F, 0, __H, __P, 0, __S, __T, __U, __D, __I, __O, -1 };
static const short pKashirajima[] = {
    __A, __k, __i, __o, 0, __K, __a, __s, __h, __i, __r, __a, __j, __i, __m, __a, -1
};
static const short pSenba[] = { __T, __a, __k, __a, __t, __s, __u, __n, __a, 0, __S, __e, __n, __b, __a, -1 };
static const short pNakada[] = { -1 };
static const short pKuroki[] = { __N, __o, __b, __u, __y, __u, __k, __i, 0, __K, __u, __r, __o, __k, __i, -1 };
static const short pTakeshima[] = { __E, __i, __j, __i, 0, __T, __a, __k, __e, __s, __h, __i, __m, __a, -1 };
static const short pOohara[] = { __K, __a, __z, __u, __h, __i, __r, __o, 0, __O, __o, __h, __a, __r, __a, -1 };
static const short pOotsuki[] = { __A, __k, __i, __r, __a, 0, __O, __o, __t, __s, __u, __k, __i, -1 };
static const short pFung[] = { __F, __a, __n, __g, -1 };
static const short pMori[] = { __A, __y, __a, __k, __o, 0, __M, __o, __r, __i, -1 };
static const short pSasaki[] = { __N, __a, __t, __s, __u, __e, 0, __S, __a, __s, __a, __k, __i, -1 };
static const short pUchida[] = { __S, __a, __t, __o, __s, __h, __i, 0, __U, __c, __h, __i, __d, __a, -1 };
static const short pPoleToWin[] = { __P, __o, __l, __e, 0, __t, __o, 0, __w, __i, __n, 0, __l, __t, __d, __period, -1 };
static const short pNakakuki[] = { __S, __e, __i, __i, __c, __h, __i, 0, __N, __a, __k, __a, __k, __u, __k, __i, -1 };
static const short pAcclaim[] = { __A, __c, __c, __l, __a, __i, __m, 0, __C, __r, __e, __d, __i, __t, __s, -1 };
static const short pProductDevelopment[] = {
    __P, __r, __o, __d, __u, __c, __t, 0, __D, __e, __v, __e, __l, __o, __p, __m, __e, __n, __t, -1
};
static const short pProductDevelopmentVP[] = {
    __P, __r, __o, __d, __u, __c, __t, 0, __D, __e, __v, __e, __l, __o, __p, __m, __e, __n, __t, 0, __V, __P, -1
};
static const short pBrettGow[] = { __B, __r, __e, __t, __t, 0, __G, __o, __w, -1 };
static const short pProducer[] = { __P, __r, __o, __d, __u, __c, __e, __r, -1 };
static const short pEricHendrickson[] = {
    __E, __r, __i, __c, 0, __H, __e, __n, __d, __r, __i, __c, __k, __s, __o, __n, -1
};
static const short pMarketing[] = { __M, __a, __r, __k, __e, __t, __i, __n, __g, -1 };
static const short pBrandDirector[] = { __B, __r, __a, __n, __d, 0, __D, __i, __r, __e, __c, __t, __o, __r, -1 };
static const short pEvanStein[] = { __E, __v, __a, __n, 0, __S, __t, __e, __i, __n, -1 };
static const short pMarketingManager[] = {
    __M, __a, __r, __k, __t, __i, __n, __g, 0, __M, __a, __n, __a, __g, __e, __r, -1
};
static const short pChristinaRecchio[] = {
    __C, __h, __r, __i, __s, __t, __i, __n, __a, 0, __R, __e, __c, __c, __h, __i, __o, -1
};
static const short pEuropeanBrandDirector[] = {
    __E, __u, __r, __o, __p, __e, __a, __n, 0, __B, __r, __a, __n, __d, 0, __D, __i, __r, __e, __c, __t, __o, __r, -1
};
static const short pNedBrowning[] = { __N, __e, __d, 0, __B, __r, __o, __w, __n, __i, __n, __g, -1 };
static const short pPRManager[] = { __P, __R, 0, __M, __a, __n, __a, __g, __e, __r, -1 };
static const short pLauraHeeb[] = { __L, __a, __u, __r, __a, 0, __H, __e, __e, __b, -1 };
static const short pConsumerServiceManager[] = {
    __C, __o, __n, __s, __u, __m, __e, __r, 0, __S, __e, __r, __v, __i, __c, __e, 0, __M, __a, __n, __a, __g, __e, __r,
    -1
};
static const short pTaraSchiraldi[] = { __T, __a, __r, __a, 0, __S, __c, __h, __i, __r, __a, __l, __d, __i, -1 };
static const short pDirectorCreativeServices[] = {
    __D, __i, __r, __e, __c, __t, __o, __r, __camma, __C, __r, __e, __a, __t, __i, __v, __e, 0, __S, __e, __r, __v, __i,
    __c, __e, __s, -1
};
static const short pScottJenkins[] = { __S, __c, __o, __t, __t, 0, __J, __e, __n, __k, __i, __n, __s, -1 };
static const short pDigitalMediaGroup[] = {
    __D, __i, __g, __i, __t, __a, __l, 0, __M, __e, __d, __i, __a, 0, __G, __r, __o, __u, __p, -1
};
static const short pJackScalici[] = { __J, __a, __c, __k, 0, __S, __c, __a, __l, __i, __c, __i, -1 };
static const short pJasonBrown[] = { __J, __a, __s, __o, __n, 0, __B, __r, __o, __w, __n, -1 };
static const short pInformationSystemsDept[] = {
    __I, __n, __f, __o, __r, __m, __a, __t, __i, __o, __n, 0, __S, __y, __s, __t, __e, __m, 0, __D, __e, __p, __t,
    __period, -1
};
static const short pISITSeniorManagers[] = {
    __I, __S, __slash, __I, __T, 0, __S, __e, __n, __i, __o, __r, 0, __M, __a, __n, __a, __g, __e, __r, __s, -1
};
static const short pKevinDenehy[] = { __K, __e, __v, __i, __n, 0, __D, __e, __n, __e, __h, __y, -1 };
static const short pISITManagers[] = { __I, __S, __slash, __I, __T, 0, __M, __a, __n, __a, __g, __e, __r, __s, -1 };
static const short pChrisMaher[] = { __C, __h, __r, __i, __s, 0, __M, __a, __h, __e, __r, -1 };
static const short pDavidPollick[] = { __D, __a, __v, __i, __d, 0, __P, __o, __l, __l, __i, __c, __k, -1 };
static const short pISITSupervisors[] = {
    __I, __S, __slash, __I, __T, 0, __S, __u, __p, __e, __r, __v, __i, __s, __o, __r, __s, -1
};
static const short pLeighBusch[] = { __L, __e, __i, __g, __h, 0, __B, __u, __s, __c, __h, -1 };
static const short pAndyBasile[] = { __A, __n, __d, __y, 0, __B, __a, __s, __i, __l, __e, -1 };
static const short pISITTechnicians[] = {
    __I, __S, __slash, __I, __T, 0, __T, __e, __c, __h, __n, __i, __c, __i, __a, __n, __s, -1
};
static const short pMikeSterzel[] = { __M, __i, __k, __e, 0, __S, __t, __e, __r, __z, __e, __l, -1 };
static const short pChristopher[] = {
    __C, __h, __r, __i, __s, __t, __o, __p, __h, __e, __r, 0, __C, __o, __p, __p, __o, __l, __a, -1
};
static const short pJoshRogers[] = { __J, __o, __s, __h, 0, __R, __o, __g, __e, __r, __s, -1 };
static const short pQuality[] = {
    __Q, __u, __a, __l, __i, __t, __y, 0, __A, __s, __s, __u, __r, __a, __n, __c, __e, -1
};
static const short pQAManager[] = { __Q, __A, 0, __M, __a, __n, __a, __g, __e, __r, -1 };
static const short pBrianRegan[] = { __B, __r, __i, __a, __n, 0, __R, __e, __g, __a, __n, -1 };
static const short pQASupervisors[] = { __Q, __A, 0, __S, __u, __p, __e, __r, __v, __i, __s, __o, __r, __s, -1 };
static const short pMikePietrafesa[] = { __M, __i, __k, __e, 0, __P, __i, __e, __t, __r, __a, __f, __e, __s, __a, -1 };
static const short pMattCanonico[] = { __M, __a, __t, __t, 0, __C, __a, __n, __o, __n, __i, __c, __o, -1 };
static const short pSrLeadAnalysts[] = {
    __S, __r, __period, 0, __L, __e, __a, __d, 0, __A, __n, __a, __l, __y, __s, __t, __s, -1
};
static const short pDaren[] = { __D, __a, __r, __e, __n, 0, __C, __h, __e, __n, __c, __i, __n, __s, __k, __i, -1 };
static const short pMartin[] = { __M, __a, __r, __t, __i, __n, 0, __G, __l, __a, __n, __t, __z, -1 };
static const short pLeadAnalysts[] = { __L, __e, __a, __d, 0, __A, __n, __a, __l, __y, __s, __t, __s, -1 };
static const short pBillHandworth[] = { __B, __i, __l, __l, 0, __H, __a, __n, __d, __w, __o, __r, __t, __h, -1 };
static const short pJennifer[] = { __J, __e, __n, __n, __i, __f, __e, __r, 0, __S, __i, __m, __o, __n, __e, -1 };
static const short pProjectLeads[] = { __P, __r, __o, __j, __e, __c, __t, 0, __L, __e, __a, __d, __s, -1 };
static const short pLeeLueken[] = { __L, __e, __e, 0, __L, __u, __e, __k, __e, __n, -1 };
static const short pChrisKnowles[] = { __C, __h, __r, __i, __s, 0, __K, __n, __o, __w, __l, __e, __s, -1 };
static const short pTesters[] = { __T, __e, __s, __t, __e, __r, __s, __coron, -1 };
static const short pChristian[] = {
    __C, __h, __r, __i, __s, __t, __i, __a, __n, 0, __J, __o, __h, __n, __s, __o, __n, -1
};
static const short pJoeCarbone[] = { __J, __o, __e, 0, __C, __a, __r, __b, __o, __n, __e, -1 };
static const short pSeanSharp[] = { __S, __e, __a, __n, 0, __S, __h, __a, __r, __p, -1 };
static const short pMark[] = { __M, __a, __r, __k, 0, __B, __e, __r, __k, __o, __w, __i, __t, __z, -1 };
static const short pZoneU0[] = { __Y, __o, __u, __sq, __v, __e, 0, __f, __o, __u, __n, __d, 0, __t, __h, __e, -1 };
static const short pZoneU1[] = { __a, __n, __c, __i, __e, __n, __t, 0, __g, __l, __o, __w, __i, __n, __g, -1 };
static const short pZoneU2[] = {
    __t, __r, __e, __a, __s, __u, __r, __e, __s, 0, __o, __f, 0, __g, __o, __l, __d, __period, -1
};
static const short pZoneV0[] = {
    __P, __e, __a, __c, __e, 0, __a, __n, __d, 0, __t, __r, __a, __n, __q, __u, __i, __l, __i, __t, __y, -1
};
static const short pZoneV1[] = { __w, __i, __t, __h, 0, __b, __l, __u, __e, 0, __s, __k, __i, __e, __s, __camma, -1 };
static const short pZoneV2[] = {
    __c, __l, __o, __u, __d, __s, __camma, 0, __a, __n, __d, 0, __n, __a, __t, __u, __r, __e, __period, -1
};
static const short pZoneW0[] = { __Y, __o, __u, __sq, __v, __e, 0, __m, __a, __d, __e, 0, __i, __t, 0, __u, __p, -1 };
static const short pZoneW1[] = { __t, __o, 0, __h, __e, __r, __e, __period, -1 };
static const short pZoneW2[] = { __Y, __o, __u, __sq, __v, __e, 0, __n, __o, __w, -1 };
static const short pZoneW3[] = { __b, __e, __c, __o, __m, __e, 0, __a, 0, __k, __i, __n, __g, __period, -1 };
static const short pZoneX0[] = {
    __Y, __o, __u, __sq, __v, __e, 0, __r, __e, __a, __c, __h, __e, __d, 0, __t, __h, __e, -1
};
static const short pZoneX1[] = { __G, __o, __d, __d, __e, __s, __s, 0, __o, __f, 0, __G, __o, __o, __d, -1 };
static const short pZoneX2[] = { __F, __o, __r, __t, __u, __n, __e, 0, __a, __t, 0, __l, __a, __s, __t, __period, -1 };
static const short pZoneX3[] = {
    __W, __h, __a, __t, 0, __d, __o, 0, __y, __o, __u, 0, __w, __i, __s, __h, 0, __f, __o, __r, __hatena, -1
};
static const short pZoneY0[] = {
    __A, __h, __h, __h, __period, __period, __period, 0, __T, __h, __i, __s, 0, __t, __a, __k, __e, __s, -1
};
static const short pZoneY1[] = {
    __m, __e, 0, __b, __a, __c, __k, 0, __a, 0, __f, __e, __w, 0, __y, __e, __a, __r, __s, __period, -1
};
static const short pZoneY2[] = { __I, 0, __c, __a, __n, 0, __i, __n, 0, __r, __e, __l, __a, __x, -1 };
static const short pZoneY3[] = {
    __n, __o, __s, __t, __a, __l, __g, __i, __c, 0, __b, __l, __i, __s, __s, __period, -1
};
static const short pZoneZ0[] = {
    __Y, __o, __u, __sq, __v, __e, 0, __r, __e, __a, __c, __h, __e, __d, 0, __t, __h, __e, -1
};
static const short pZoneZ1[] = { __G, __o, __l, __d, __e, __n, 0, __C, __i, __t, __y, __camma, 0, __t, __h, __e, -1 };
static const short pZoneZ2[] = {
    __a, __n, __c, __i, __e, __n, __t, 0, __c, __i, __t, __y, 0, __o, __f, 0, __l, __i, __g, __h, __t, __period, -1
};
static const short pZoneZ3[] = { __Y, __o, __u, __sq, __v, __e, 0, __b, __e, __g, __u, __n, 0, __t, __o, -1 };
static const short pZoneZ4[] = {
    __d, __i, __s, __c, __o, __v, __e, __r, 0, __o, __f, 0, __l, __e, __g, __e, __n, __d, __period, -1
};
static const short pZone_0[] = { __I, __sq, __v, __e, 0, __e, __n, __t, __e, __r, __e, __d, 0, __t, __h, __e, -1 };
static const short pZone_1[] = {
    __c, __o, __s, __m, __o, __s, 0, __a, __n, __d, 0, __n, __o, __t, __h, __i, __n, __g, 0, __i, __s, -1
};
static const short pZone_2[] = { __m, __o, __v, __i, __n, __g, __period, -1 };
static const short pZone_3[] = { __T, __h, __i, __s, 0, __m, __u, __s, __t, 0, __b, __e, 0, __t, __h, __e, -1 };
static const short pZone_4[] = {
    __e, __d, __g, __e, 0, __o, __f, 0, __t, __h, __e, 0, __u, __n, __i, __v, __e, __r, __s, __e, __period, -1
};
static const short pMog0[] = {
    __L, __e, __t, __sq, __s, 0, __b, __e, __g, __i, __n, 0, __A, __w, __a, __r, __d, __s, 0, __C, __e, __r, __e, __m,
    __o, __n, __y, __period, -1
};
static const short pMog1[] = {
    __F, __i, __r, __s, __t, 0, __P, __l, __a, __c, __e, 0, __i, __s, 0, __M, __o, __g, __period, -1
};
static const short pMog2[] = {
    __dq, __T, __h, __a, __n, __k, 0, __y, __o, __u, __period, 0, __I, 0, __v, __o, __w, 0, __t, __o, 0, __k, __e, __e,
    __p, 0, __g, __o, __i, __n, __g, __period, __dq, -1
};
static const short pPukadon0[] = {
    __T, __h, __e, 0, __b, __a, __t, __t, __l, __e, 0, __e, __n, __d, __e, __d, 0, __a, __n, __d, 0, __P, __u, __k, __a,
    __d, __o, __n, -1
};
static const short pPukadon1[] = {
    __r, __e, __t, __u, __r, __n, __e, __d, 0, __h, __o, __m, __e, 0, __h, __a, __p, __p, __i, __l, __y, __period, -1
};
static const short pPinky0[] = {
    __P, __i, __n, __k, __y, 0, __w, __o, __n, 0, __a, __n, __d, 0, __i, __n, 0, __a, 0, __s, __w, __e, __e, __t, 0,
    __v, __o, __i, __c, __e, 0, __f, __i, __l, __l, __e, __d, -1
};
static const short pPinky1[] = {
    __w, __i, __t, __h, 0, __a, 0, __r, __h, __y, __t, __h, __m, 0, __s, __a, __n, __g, 0, __a, 0, __s, __o, __n, __g,
    0, __o, __f, 0, __v, __i, __c, __t, __o, __r, __y, __period, -1
};
static const short pWolo0[] = {
    __Y, __o, __u, __r, 0, __r, __e, __w, __a, __r, __d, 0, __i, __s, 0, __a, __l, __l, 0, __t, __h, __e, 0, __c, __a,
    __n, __d, __y, 0, __y, __o, __u, 0, __c, __a, __n, 0, __e, __a, __t, -1
};
static const short pWolo1[] = { __f, __o, __r, 0, __1, __0, 0, __y, __e, __a, __r, __s, __period, -1 };
static const short pWolo2[] = {
    __dq, __O, __h, __bikkuri, __bikkuri, 0, __H, __o, __w, 0, __c, __a, __n, 0, __I, 0, __c, __a, __r, __r, __y, 0,
    __i, __t, 0, __h, __o, __m, __e, __hatena, __dq, -1
};
static const short pMr_A0[] = {
    __M, __r, __period, __at, 0, __h, __a, __s, 0, __d, __e, __f, __e, __a, __t, __e, __d, 0, __K, __a, __t, __z, __e,
    __period, -1
};
static const short pMr_A1[] = {
    __B, __u, __t, 0, __c, __o, __u, __l, __d, 0, __n, __o, __t, 0, __f, __i, __n, __d, 0, __a, 0, __d, __o, __c, __t,
    __o, __r, __period, -1
};
static const short pMr_A2[] = {
    __T, __h, __e, 0, __j, __o, __u, __r, __n, __e, __y, 0, __i, __s, 0, __c, __o, __n, __t, __i, __n, __u, __e, __s,
    __period, __period, __period, -1
};
static const short pMissT0[] = {
    __T, __h, __e, 0, __b, __a, __t, __t, __l, __e, 0, __e, __n, __d, __e, __d, 0, __a, __n, __d, 0, __M, __i, __s, __s,
    0, __T, 0, __b, __e, __g, __a, __n, 0, __h, __e, __r, -1
};
static const short pMissT1[] = { __w, __a, __l, __k, 0, __o, __f, 0, __f, __a, __m, __e, __period, -1 };
static const short pMissT2[] = {
    __T, __h, __o, __u, __g, __h, 0, __s, __h, __e, 0, __i, __s, 0, __p, __o, __p, __u, __l, __a, __r, __camma, 0, __s,
    __h, __e, 0, __w, __i, __l, __l, 0, __b, __e, -1
};
static const short pMissT3[] = {
    __c, __h, __a, __l, __l, __e, __n, __g, __e, __d, 0, __a, __g, __a, __i, __n, 0, __f, __o, __r, 0, __t, __h, __e, 0,
    __t, __o, __p, 0, __s, __p, __o, __t, __period, -1
};
static const short pCatch0[] = {
    __dq, __C, __a, __t, __c, __h, __dq, 0, __w, __o, __n, 0, __t, __h, __e, 0, __g, __a, __m, __e, __camma, 0, __b,
    __u, __t, 0, __i, __t, __sq, __s, 0, __n, __o, __t, -1
};
static const short pCatch1[] = { __q, __u, __i, __t, __e, 0, __f, __i, __n, __i, __s, __h, __e, __d, __period, -1 };
static const short pCatch2[] = {
    __L, __e, __t, __sq, __s, 0, __c, __o, __n, __t, __i, __n, __u, __e, 0, __t, __o, 0, __l, __o, __o, __k, 0, __f,
    __o, __r, 0, __m, __o, __r, __e, 0, __a, __r, __t, __i, __c, __l, __e, __s, __period, -1
};
static const short pTomYum0[] = {
    __T, __o, __m, 0, __and, 0, __Y, __u, __m, 0, __b, __e, __c, __a, __m, __e, 0, __k, __i, __n, __g, __s, 0, __a, __f,
    __t, __e, __r, 0, __b, __e, __a, __t, __i, __n, __g, -1
};
static const short pTomYum1[] = { __t, __h, __e, 0, __W, __a, __r, __l, __o, __c, __k, __period, -1 };
static const short pTomYum2[] = {
    __T, __h, __e, 0, __l, __a, __n, __d, 0, __t, __h, __e, __n, 0, __r, __e, __m, __a, __i, __n, __e, __d, 0, __p, __e,
    __a, __c, __e, __f, __u, __l, 0, __f, __o, __r, __e, __v, __e, __r, __period, -1
};
static const short pFungila0[] = {
    __F, __u, __n, __g, __i, __l, __a, 0, __w, __h, __o, 0, __t, __r, __i, __p, __p, __e, __d, 0, __K, __a, __t, __z,
    __e, 0, __i, __s, 0, __h, __e, __r, __e, 0, __n, __o, __t, -1
};
static const short pFungila1[] = {
    __b, __e, __c, __a, __u, __s, __e, 0, __o, __f, 0, __h, __i, __s, 0, __s, __k, __i, __l, __l, __camma, 0, __b, __u,
    __t, 0, __b, __e, __c, __a, __u, __s, __e, 0, __o, __f, -1
};
static const short pFungila2[] = { __h, __i, __s, 0, __d, __e, __c, __e, __i, __t, __period, -1 };
static const short pKatze0[] = {
    __T, __h, __e, __r, __e, 0, __i, __s, 0, __r, __e, __a, __l, __l, __y, 0, __n, __o, 0, __o, __n, __e, 0, __w, __h,
    __o, 0, __c, __a, __n, -1
};
static const short pKatze1[] = { __c, __h, __a, __l, __l, __e, __g, __e, 0, __h, __i, __m, __period, -1 };
static const short pKatze2[] = {
    __C, __o, __n, __q, __u, __e, __r, 0, __t, __h, __e, 0, __U, __n, __i, __v, __e, __r, __s, __e, 0, __n, __e, __x,
    __t, __period, -1
};
static const EDMES edZoneU[] = {
    { pZoneU0, 1, 0, 0 },
    { pZoneU1, 1, 0, 1 },
    { pZoneU2, 1, 0, 2 },
    { NULL, 0, 0, 0 }
};
static const EDMES edZoneV[] = {
    { pZoneV0, 1, 0, 0 },
    { pZoneV1, 1, 0, 1 },
    { pZoneV2, 1, 0, 2 },
    { NULL, 0, 0, 0 }
};
static const EDMES edZoneW[] = {
    { pZoneW0, 1, 0, 0 },
    { pZoneW1, 1, 0, 1 },
    { pZoneW2, 1, 0, 2 },
    { pZoneW3, 1, 0, 3 },
    { NULL, 0, 0, 0 }
};
static const EDMES edZoneX[] = {
    { pZoneX0, 1, 0, 0 },
    { pZoneX1, 1, 0, 1 },
    { pZoneX2, 1, 0, 2 },
    { pZoneX3, 1, 0, 3 },
    { NULL, 0, 0, 0 }
};
static const EDMES edZoneY[] = {
    { pZoneY0, 1, 0, 0 },
    { pZoneY1, 1, 0, 1 },
    { pZoneY2, 1, 0, 2 },
    { pZoneY3, 1, 0, 3 },
    { NULL, 0, 0, 0 }
};
static const EDMES edZoneZ[] = {
    { pZoneZ0, 1, 0, 0 },
    { pZoneZ1, 1, 0, 1 },
    { pZoneZ2, 1, 0, 2 },
    { pZoneZ3, 1, 0, 3 },
    { pZoneZ4, 1, 0, 4 },
    { NULL, 0, 0, 0 }
};
static const EDMES edZone_[] = {
    { pZone_0, 1, 0, 0 },
    { pZone_1, 1, 0, 1 },
    { pZone_2, 1, 0, 2 },
    { pZone_3, 1, 0, 3 },
    { pZone_4, 1, 0, 4 },
    { NULL, 0, 0, 0 }
};
static const EDMES edMog[] = {
    { pMog0, 1, 0, 0 },
    { pMog1, 1, 0, 1 },
    { pMog2, 1, 0, 2 },
    { NULL, 0, 0, 0 }
};
static const EDMES edPukadon[] = {
    { pPukadon0, 1, 0, 0 },
    { pPukadon1, 1, 0, 1 },
    { NULL, 0, 0, 0 }
};
static const EDMES edTomYum[] = {
    { pTomYum0, 1, 0, 0 },
    { pTomYum1, 1, 0, 1 },
    { pTomYum2, 1, 0, 2 },
    { NULL, 0, 0, 0 }
};
static const EDMES edPinky[] = {
    { pPinky0, 1, 0, 0 },
    { pPinky1, 1, 0, 1 },
    { NULL, 0, 0, 0 }
};
static const EDMES edWolo[] = {
    { pWolo0, 1, 0, 0 },
    { pWolo1, 1, 0, 1 },
    { pWolo2, 1, 0, 2 },
    { NULL, 0, 0, 0 }
};
static const EDMES edMr_A[] = {
    { pMr_A0, 1, 0, 0 },
    { pMr_A1, 1, 0, 1 },
    { pMr_A2, 1, 0, 2 },
    { NULL, 0, 0, 0 }
};
static const EDMES edMissT[] = {
    { pMissT0, 1, 0, 0 },
    { pMissT1, 1, 0, 1 },
    { pMissT2, 1, 0, 2 },
    { pMissT3, 1, 0, 3 },
    { NULL, 0, 0, 0 }
};
static const EDMES edCatch[] = {
    { pCatch0, 1, 0, 0 },
    { pCatch1, 1, 0, 1 },
    { pCatch2, 1, 0, 2 },
    { NULL, 0, 0, 0 }
};
static const EDMES edFungila[] = {
    { pFungila0, 1, 0, 0 },
    { pFungila1, 1, 0, 1 },
    { pFungila2, 1, 0, 2 },
    { NULL, 0, 0, 0 }
};
static const EDMES edKatze[] = {
    { pKatze0, 1, 0, 0 },
    { pKatze1, 1, 0, 1 },
    { pKatze2, 1, 0, 2 },
    { NULL, 0, 0, 0 }
};
static const EDMES edRoll[] = {
    { pCharacterDesign, 0, -1, 0 },
    { pAndDirection, 0, -1, 1 },
    { pSakamoto, 0, -1, 3 },
    { pProgram, 0, -1, 6 },
    { pAndDirection, 0, -1, 7 },
    { pKasuga, 0, -1, 9 },
    { pGameDesign, 0, -1, 12 },
    { pTakanashi, 0, -1, 14 },
    { pMaekawa, 0, -1, 15 },
    { pCharacterDesign, 0, -1, 18 },
    { pKikuchi, 0, -1, 20 },
    { pFujimoto, 0, -1, 22 },
    { pTokutomi, 0, -1, 24 },
    { pKousokabe, 0, -1, 26 },
    { pKagawa, 0, -1, 27 },
    { pProgram, 0, -1, 30 },
    { pDenbo, 0, -1, 32 },
    { pArai, 0, -1, 34 },
    { pDuraemon, 0, -1, 36 },
    { pSound, 0, -1, 39 },
    { pSayoko, 0, -1, 41 },
    { pNakanishi, 0, -1, 43 },
    { pSoundWave, 0, -1, 45 },
    { pManualDesign, 0, -1, 48 },
    { pMogami, 0, -1, 50 },
    { pPublicity, 0, -1, 53 },
    { pTakahashi, 0, -1, 55 },
    { pKugimiya, 0, -1, 57 },
    { pYokouchi, 0, -1, 58 },
    { pMiu, 0, -1, 59 },
    { pArata, 0, -1, 60 },
    { pTutiya, 0, -1, 61 },
    { pGameProduce, 0, -1, 64 },
    { pBucho, 0, -1, 66 },
    { pNagata, 0, -1, 67 },
    { pNagaoka, 0, -1, 68 },
    { pCast, 0, -1, 71 },
    { pKumai, 0, -1, 73 },
    { pSugawara, 0, -1, 74 },
    { pSuzuki, 0, -1, 75 },
    { pCasting, 0, -1, 78 },
    { pHalf, 0, -1, 80 },
    { pSpecialThanks, 0, -1, 83 },
    { pKashirajima, 0, -1, 85 },
    { pSenba, 0, -1, 86 },
    { pNakada, 0, -1, 87 },
    { pKuroki, 0, -1, 88 },
    { pTakeshima, 0, -1, 90 },
    { pOohara, 0, -1, 91 },
    { pOotsuki, 0, -1, 92 },
    { pFung, 0, -1, 93 },
    { pMori, 0, -1, 95 },
    { pSasaki, 0, -1, 96 },
    { pUchida, 0, -1, 97 },
    { pPoleToWin, 0, -1, 99 },
    { pGameDirection, 0, -1, 102 },
    { pAndGameDesign, 0, -1, 103 },
    { pNakakuki, 0, -1, 105 },
    { pAcclaim, 0, -1, 109 },
    { pProductDevelopment, 0, -1, 112 },
    { pProductDevelopmentVP, 0, -1, 114 },
    { pBrettGow, 0, -1, 115 },
    { pProducer, 0, -1, 117 },
    { pEricHendrickson, 0, -1, 118 },
    { pMarketing, 0, -1, 120 },
    { pBrandDirector, 0, -1, 122 },
    { pEvanStein, 0, -1, 123 },
    { pMarketingManager, 0, -1, 125 },
    { pChristinaRecchio, 0, -1, 126 },
    { pEuropeanBrandDirector, 0, -1, 128 },
    { pNedBrowning, 0, -1, 129 },
    { pPRManager, 0, -1, 131 },
    { pLauraHeeb, 0, -1, 132 },
    { pConsumerServiceManager, 0, -1, 134 },
    { pTaraSchiraldi, 0, -1, 135 },
    { pDirectorCreativeServices, 0, -1, 137 },
    { pScottJenkins, 0, -1, 138 },
    { pDigitalMediaGroup, 0, -1, 140 },
    { pJackScalici, 0, -1, 141 },
    { pJasonBrown, 0, -1, 142 },
    { pInformationSystemsDept, 0, -1, 144 },
    { pISITSeniorManagers, 0, -1, 146 },
    { pKevinDenehy, 0, -1, 147 },
    { pISITManagers, 0, -1, 149 },
    { pChrisMaher, 0, -1, 150 },
    { pDavidPollick, 0, -1, 151 },
    { pISITSupervisors, 0, -1, 153 },
    { pLeighBusch, 0, -1, 154 },
    { pAndyBasile, 0, -1, 155 },
    { pISITTechnicians, 0, -1, 157 },
    { pMikeSterzel, 0, -1, 158 },
    { pChristopher, 0, -1, 159 },
    { pJoshRogers, 0, -1, 160 },
    { pQuality, 0, -1, 162 },
    { pQAManager, 0, -1, 164 },
    { pBrianRegan, 0, -1, 165 },
    { pQASupervisors, 0, -1, 167 },
    { pMikePietrafesa, 0, -1, 168 },
    { pMattCanonico, 0, -1, 169 },
    { pSrLeadAnalysts, 0, -1, 171 },
    { pDaren, 0, -1, 172 },
    { pMartin, 0, -1, 173 },
    { pLeadAnalysts, 0, -1, 175 },
    { pBillHandworth, 0, -1, 176 },
    { pJennifer, 0, -1, 177 },
    { pProjectLeads, 0, -1, 179 },
    { pLeeLueken, 0, -1, 180 },
    { pChrisKnowles, 0, -1, 181 },
    { pTesters, 0, -1, 183 },
    { pChristian, 0, -1, 184 },
    { pJoeCarbone, 0, -1, 185 },
    { pSeanSharp, 0, -1, 186 },
    { pMark, 0, -1, 187 },
    { pThanksFor, 0, -1, 191 },
    { pAllCpStaff, 0, -1, 192 },
    { pAnd, 0, -1, 194 },
    { p_PuzzleBobble_, 0, -1, 196 },
    { pFan, 0, -1, 197 },
    { NULL, 0, 0, 0 }
};
int endingFlag;
static int endAbort;
static RomFile *edRomFile;
static TEXTRENV *efTexEnv;
static TEXTRENV *epTexEnv;
static EDMES *edMessage;
static int edBgTime;
static int edBgChangeFlag;
static short strFade[128];
static int edBgDispFlag;

/*
================
initEndTexture

Loads the textures of the ending that belongs to the character or the zone.
================
*/
static int initEndTexture(void)
{
    static EDMES *edMesTbl[17] = {
        edKatze, edMr_A, edCatch, edMog, edPukadon, edMissT, edPinky, edWolo, edTomYum, edFungila, edZoneU,
        edZoneV, edZoneW, edZoneX, edZoneY, edZoneZ, edZone_
    };
    static RomFile *edRomTbl[17] = {
        RF_ed09rom, RF_ed05rom, RF_ed01rom, RF_ed00rom, RF_ed03rom, RF_ed04rom, RF_ed02rom, RF_ed06rom, RF_ed07rom,
        RF_ed08rom, RF_ed0erom, RF_ed0brom, RF_ed0grom, RF_ed0from, RF_ed0drom, RF_ed0crom, RF_ed0arom
    };
    RomFile *rp;
    TEXTRENV *tf;
    TEXTRENV *tp;
    int b;
    int bp;
    int max;
    int i;
    int j;
    int k;

    edRomFile = NULL;

    epTexEnv = NULL;
    efTexEnv = NULL;

    switch (gameStatus.mode) {
    case HITORI_DE_PUZZLE:
        i = gameStatus.zone - 10;
        break;
    case CPU_TAISEN:
        i = pl[0].type;
        break;
    default:
        return -1;
    }
    rp = edRomFile = edRomTbl[i];
    edMessage = edMesTbl[i];

    initRacFile(rp);

    tp = ttMalloc(240);
    if ((epTexEnv = tp) == NULL) {
        return 1;
    }
    FlushCache(0);

    bp = 14332;
    k = 0;
    j = LoadTexture(tp, rp, 0, NULL);
    if (j > k) {
        k = j;
    }

    j = bp + tp->cBlock;
    tp->tex01.CBP = tp->bbb1.DBP = bp;
    tp->tex01.TBP0 = tp->bbb0.DBP = j;

    initRacFile(RF_edfnrom);

    max = RF_edfnrom[0].fileNum - 1;

    tf = ttMalloc(max * 240);
    if ((efTexEnv = tf) == NULL) {
        return 1;
    }
    FlushCache(0);

    k = 0;
    b = bp;
    for (i = 0; i < max; i++, tf++) {
        j = LoadTexture(tf, RF_edfnrom, i, NULL);
        if (j > k) {
            k = j;
        }

        j = b + tf->cBlock;
        tf->tex01.CBP = tf->bbb1.DBP = b;
        tf->tex01.TBP0 = tf->bbb0.DBP = j;

        b += tf->cBlock + tf->pBlock;
    }

    return 0;
}

/*
================
putFontED

Draws a letter of the staff roll's own font. code is one of the numbers at the top of the file.
================
*/
static int putFontED(ttOT *otp, TEXTRENV *tf, SPRITEu *sp, unsigned long gt, unsigned long pr, int x, int y, int z,
        int otz, int a, int code, int width)
{
    int u;
    int v;
    int w;
    int i;    // unused in the original as well
    int j;    // unused in the original as well

    w = 432;

    if (width == 1) {
        w = 224;
    }
    if (code > 0) {
        tf = &tf[(code >> 8) & 3];
        u = (code & 0xF) << 9;
        v = (code & 0xF0) << 5;

        SetTexture(otp, tf, otz, 1);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
        *(long *) &sp->uv0 = u | ((long) v << 16);
        *(long *) &sp->uv1 = (u + 432) | ((long) (v + 512) << 16);
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x + w)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 + 256) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        if (otz >= 0) {
            ttAdd2OTZ(shadeOTZP, otz, 1);
        }
    }
    if (width == 2) {
        w = 320;
    }
    return w;
}

static int edScrl = 0;

/*
================
dispEnding
================
*/
static int dispEnding(ttOT *otp, TEXTRENV *tf, TEXTRENV *tp, SPRITEu *sp, unsigned long gt, unsigned long pr, int z,
        int edCnt)
{
    static unsigned char plNumTbl[10] = { 9, 6, 2, 1, 4, 5, 3, 7, 8 };
    EDMES *mp;
    short *cp;
    short *fp;
    int mode;
    int scrl;
    int x;
    int y;
    int a;
    int w;
    int h;
    int i;
    int j;
    int k;
    int n;

    n = 0;

    mode = gameStatus.mode != HITORI_DE_PUZZLE;

    if (edCnt < 1140) {
        SetTexture(otp, tp, z, 0);

        if (mode) {
            x = 0;
            w = 10240;
            h = 2304;
        } else {
            x = 128;
            w = 4992;
            h = 3328;
        }
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = w | ((long) (h * 2) << 16);
        x += (FB_CENTER_X << 4) - 5120u;
        y = (FB_CENTER_Y << 4) + -1664u;
        *(long *) &sp->xyz0 = x | ((long) y << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (x + w) | ((long) (y + h) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        n++;
        ttAdd2OTZ(shadeOTZP, z, 1);

        if (mode == 0) {
            if (edCnt == 0) {
                SetCharacterColor(pl[0].side == 0, plNumTbl[pl[0].type], 1);
                ChangePlAnm(pl[0].side == 0, 0);
            } else if (edCnt == 600) {
                ChangePlAnm(pl[0].side == 0, 1);
            }

            x = 7680;
            y = 3584;
            charInv[1] = (pl[0].color + 1) & 1;
            i = PutCharacter(otp, sp, plNumTbl[pl[0].type], pl[0].side == 0, (FB_CENTER_X << 4) - 5120u + x,
                    (FB_CENTER_Y << 4) - 2048u + y, z, 128, 0);
            sp = &sp[i];
            n += i;

            if (pl[0].type == PLK_TOMYUM) {
                ExecTomYumConfetti(pl[0].side == 0, x, y, z);
            }
        }

        SetTexture(otp, tf, z, -1);

        fp = strFade;
        for (mp = edMessage; (cp = mp->p) != NULL; mp++) {
            if (mode) {
                x = 416;
                y = 5376;
            } else {
                x = 5376;
                y = 1024;
            }
            y += mp->y * 512;

            while (*cp >= 0) {
                if (*cp) {
                    i = *fp;
                    i += 2;
                    if (i > 128) {
                        i = 128;
                    }
                    *fp++ = i;
                    if (i < 0) {
                        i = 0;
                    }
                } else {
                    i = 0;
                }

                x += putFontED(otp, tf, sp, gt, pr, x, y, z, z, i, *cp++, mp->col);
                sp++;
                n++;
            }
        }

        if (edCnt < 300) {
            a = 128 - edCnt * 128 / 300;
        } else if (edCnt >= 840) {
            a = 128 - (1140 - edCnt) * 128 / 300;
        } else {
            a = 0;
        }
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;

        *(long *) &sp->prim = 326;
        *(long *) &sp->rgbaq0 = (long) a << 24;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        n++;
        ttAdd2OTZ(shadeOTZP, z, 1);
    }

    if (edCnt >= 1140) {
        i = edCnt - 1140;
        if (i > 7860) {
            i = 7860;
        }
        scrl = i * 109568 / 7860 - 8192;

        SetTexture(otp, tf, z, -1);

        for (mp = edRoll; (cp = mp->p) != NULL; mp++) {
            y = mp->y * 512;
            y -= scrl;
            if (y < -512) {
                continue;
            }
            if (y > 8192) {
                break;
            }
            x = mp->x;
            if (x < 0) {
                for (j = 0; cp[j] >= 0;) {
                    j++;
                }
                j *= 320;

                x = (10240 - j) / 2;
            } else {
                x *= 16;
            }
            while (*cp >= 0) {
                x += putFontED(otp, tf, sp, gt, pr, x, y, z, z, 128, *cp++, 2);
                sp++;
                n++;
            }
        }

        y = 101376 - scrl;

        i = edCnt - 9180;
        if (i < 0) {
            a = 128;
        } else {
            a = (120 - i) * 128 / 120;
            if (a < 0) {
                a = 0;
            }
        }
        if (y <= 8192) {
            SetTexture(otp, &tf[3], z, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x3800A00;
            x = (FB_CENTER_X << 4) + -1280u;
            i = y / 2 + ((FB_CENTER_Y << 4) - 2048u) + 1824;
            *(long *) &sp->xyz0 = x | ((long) i << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (x + 2560) | ((long) (i + 448) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            n++;
            ttAdd2OTZ(shadeOTZP, z, 1);
        }

        y += 1024;
        if (y <= 8192) {
            x = -64;
            y >>= 4;

            k = dispButtonIcon(otp, sp, x + 3, y + 3, z, a, 3);
            sp = &sp[k];
            n += k;

            if (mode) {
                i = 7;
                j = 6;
            } else {
                i = 6;
                j = 7;
            }
            k = dispButtonIcon(otp, sp, x + 32, y, z, a, i);
            sp = &sp[k];
            n += k;
            k = dispButtonIcon(otp, sp, x + 64, y, z, a, j);
            sp = &sp[k];
            n += k;

            k = dispButtonIcon(otp, sp, x + 99, y + 3, z, a, 3);
            sp = &sp[k];
            n += k;
            ttAdd2OTZ(shadeOTZP, z, 4);
        }
    }

    return n;
}

/*
================
endingBgDispTask
================
*/
static void endingBgDispTask(void)
{
    SPRITEu fadePkt;    // unused in the original as well
    ZONE *zp;
    int mode;
    int times;
    int wait;
    int zone;
    int round;
    int i;
    int j;    // unused in the original as well
    int k;    // unused in the original as well

    mode = gameStatus.mode != HITORI_DE_PUZZLE;

    times = mode ? 10 : 6;

    wait = edBgTime;

    zone = -1;
    round = 0;

    while (endAbort == 0) {
        if (wait <= 0) {
            if (times > 0) {
                times--;

                if (mode) {
                    i = round++;
                } else {
                    zp = &zoneData[zone + 1];

                    i = zp->next[zp->way];

                    i = zoneData[i].id;
                    zone = i;
                }

                gameStatus.roundTimer = 0;

                wait += mode ? 756 : 1260;

                edBgTime = wait;

                edBgChangeFlag = 120;

                InitBG(i, NULL);
            }
        }

        DispBG();

        ttDelayTask(1);

        if (edBgChangeFlag > 0) {
            edBgChangeFlag--;
        }

        wait = edBgTime;
        if (wait <= 0) {
            FreeBG();

            if (times <= 0) {
                break;
            }
        }
    }

    FreeBG();

    edBgDispFlag = 0;
}

/*
================
endingDemo

Runs the ending until it is over or a button ends it.
================
*/
static void endingDemo(void)
{
    SPRITEu spTop[512];
    TEXTRENV *tf;
    TEXTRENV *tp;
    unsigned long gt;
    unsigned long pr;
    int edCnt;
    int bgFade;
    int x;    // unused in the original as well
    int y;    // unused in the original as well
    int z;
    int i;
    int j;
    int k;    // unused in the original as well

    gt = 0x6400000000008001L;

    pr = 342;

    z = 141;

    tf = efTexEnv;
    tp = epTexEnv;

    seq_on(SEQ_ENDING, 1, playSeq, sequence);

    edCnt = 0;

    edBgDispFlag = 0;

    edBgChangeFlag = 0;

    edBgTime = 0;

    for (i = 0, j = -300; i < 128; i++, j -= 12) {
        strFade[i] = j;
    }

    do {
        setDefaultEnv(shadeOTP);
        ttAdd2OTZ(shadeOTZP, z, 1);

        if (edCnt >= 1140) {
            if (--edBgTime < 0) {
                edBgTime = 0;
            }
            if (edCnt == 1140) {
                if (ttStartTask(TGROUP, endingBgDispTask, 0, 4096, TPRIO) < 0) {
                    endAbort = -1;
                }

                edBgDispFlag = 1;
            }
        }

        if (edBgChangeFlag > 0) {
            bgFade = edBgChangeFlag * 128 / 120;
        } else {
            i = 120 - edBgTime;
            if (i > 0) {
                bgFade = i * 128 / 120;
            } else {
                bgFade = 0;
            }
        }
        *(long *) &spTop[0].gt0 = gt;
        ((long *) &spTop[0].gt0)[1] = 0x535310;

        *(long *) &spTop[0].prim = 326;
        *(long *) &spTop[0].rgbaq0 = (long) bgFade << 24;
        *(long *) &spTop[0].xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
        *(long *) &spTop[0].xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
        OT_REF(shadeOTP, spTop, 4);
        ttAdd2OTZ(shadeOTZP, z, 1);

        dispEnding(shadeOTP, tf, tp, &spTop[1], gt, pr, z, edCnt);

        edCnt++;
        if (edCnt >= 9300) {
            endAbort = -1;
            break;
        }
        gameStatus.roundTimer++;

        ttDelayTask(1);
    } while (endAbort == 0);

end:
    if (endAbort < 0) {
        stopBgm(BGM_ENDING);

        ttDelayTask(10);

        for (i = 0; edBgDispFlag; i++) {
            ttDelayTask(1);
        }
    }
}

/*
================
endingCtrlTask
================
*/
static void endingCtrlTask(void)
{
    TEXTRENV *tp;    // unused in the original as well
    int i;    // unused in the original as well

    ttDelayTask(10);
    loadBgm(BGM_ENDING, 2);

    endingDemo();

    initRacFile(edRomFile);
    initRacFile(RF_edfnrom);

    endingFlag = 0;
}

/*
================
StartEnding
================
*/
void StartEnding(void)
{
    int i;

    transDelayFunc = NULL;

    endingFlag = 0;

    endAbort = 0;

    i = initEndTexture();
    if (i) {
        endAbort = -1;
        goto end;
    }
    if (ttStartTask(TGROUP, endingCtrlTask, 0, 0x10000, TPRIO) < 0) {
        endAbort = -1;
        goto end;
    }
    endingFlag = 1;

    do {
        ttDelayTask(1);

        i = inkeyP[0]->rawData;

        if (i & PADdemobreak) {
            if (endAbort == 0) {
                endAbort = -1;
            }
            break;
        }
    } while (endAbort == 0);

end:
    if (endAbort < 0) {
        for (i = 0; endingFlag; i++) {
            ttDelayTask(1);
        }

        if (epTexEnv) {
            ttFree(epTexEnv);
        }
        if (efTexEnv) {
            ttFree(efTexEnv);
        }
    }

    transDelayFunc = nowLoading;
}
