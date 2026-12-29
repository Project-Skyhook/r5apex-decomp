// Source Engine game/shared: TranslateWeaponActivity implementation.
#include "tier0/platform.h"

extern "C" bool UsesAlternateActivities_14101AB30(void* weapon);

// @decomp va=0x14101aba0 symbol=TranslateWeaponActivity_14101ABA0 status=cleaned name=TranslateWeaponActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int TranslateWeaponActivity_14101ABA0(void* weapon, int activity)
{
    if (UsesAlternateActivities_14101AB30(weapon))
    {
        switch (activity)
        {
        case 449: return 579;
        case 451: return 580;
        case 453: return 581;
        case 455: return 582;
        case 456: return 583;
        case 457: return 584;
        case 458: return 585;
        case 460: return 586;
        case 461: return 587;
        case 462: return 588;
        case 463: return 589;
        case 464: return 590;
        case 465: return 591;
        case 466: return 592;
        case 467: return 593;
        case 468: return 594;
        case 469: return 595;
        case 470: return 596;
        case 471: return 597;
        case 472:
        case 473:
        case 474:
        case 475:
        case 476: return 598;
        case 478: return 599;
        case 484: return 600;
        case 485: return 601;
        case 486: return 602;
        case 487: return 603;
        case 488: return 604;
        case 489: return 605;
        case 490: return 606;
        case 491: return 607;
        case 499: return 608;
        case 500: return 609;
        case 501: return 610;
        case 502: return 611;
        case 503: return 612;
        case 504: return 613;
        case 505: return 614;
        case 506: return 615;
        case 507: return 616;
        case 508: return 617;
        case 509: return 618;
        case 510: return 619;
        case 511: return 620;
        case 512: return 621;
        case 513: return 622;
        case 514: return 623;
        case 515: return 624;
        case 516: return 625;
        case 517: return 626;
        case 518: return 627;
        case 519: return 628;
        case 520: return 629;
        case 521: return 630;
        case 522: return 631;
        case 523: return 632;
        case 524: return 633;
        case 525: return 634;
        case 537: return 635;
        case 538: return 636;
        case 539: return 637;
        case 540: return 638;
        case 542: return 639;
        case 543: return 640;
        case 544: return 641;
        case 545: return 642;
        case 546: return 643;
        case 549: return 644;
        case 550: return 645;
        case 551: return 646;
        case 552: return 647;
        case 566: return 648;
        }
    }
    return activity;
}
