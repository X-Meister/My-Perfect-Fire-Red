#include "global.h"
#include "mpfr_starters.h"
#include "event_data.h"
#include "pokemon.h"
#include "data.h"
#include "constants/species.h"
#include "constants/trainers.h"
#include "constants/opponents.h"

// My Perfect Fire Red: regional starter trios. See include/mpfr_starters.h.

// [region][role][stage]; role 0 Grass, 1 Water, 2 Fire (vanilla VAR_STARTER_MON order).
static const u16 sStarterLines[MPFR_STARTERS_COUNT][3][3] =
{
    [MPFR_STARTERS_KANTO] =
    {
        {SPECIES_BULBASAUR, SPECIES_IVYSAUR, SPECIES_VENUSAUR},
        {SPECIES_SQUIRTLE, SPECIES_WARTORTLE, SPECIES_BLASTOISE},
        {SPECIES_CHARMANDER, SPECIES_CHARMELEON, SPECIES_CHARIZARD},
    },
    [MPFR_STARTERS_JOHTO] =
    {
        {SPECIES_CHIKORITA, SPECIES_BAYLEEF, SPECIES_MEGANIUM},
        {SPECIES_TOTODILE, SPECIES_CROCONAW, SPECIES_FERALIGATR},
        {SPECIES_CYNDAQUIL, SPECIES_QUILAVA, SPECIES_TYPHLOSION},
    },
    [MPFR_STARTERS_HOENN] =
    {
        {SPECIES_TREECKO, SPECIES_GROVYLE, SPECIES_SCEPTILE},
        {SPECIES_MUDKIP, SPECIES_MARSHTOMP, SPECIES_SWAMPERT},
        {SPECIES_TORCHIC, SPECIES_COMBUSKEN, SPECIES_BLAZIKEN},
    },
};

static u32 GetRegion(void)
{
    u32 region = VarGet(VAR_MPFR_STARTER_REGION);
    return region < MPFR_STARTERS_COUNT ? region : MPFR_STARTERS_KANTO;
}

// Special: VAR_RESULT = first-stage species for role VAR_0x8004 in the chosen region.
u16 GetMpfrStarterSpecies(void)
{
    u32 role = gSpecialVar_0x8004;
    if (role > 2)
        role = 0;
    return sStarterLines[GetRegion()][role][0];
}

static bool32 IsRivalTrainer(u16 trainerId)
{
    switch (GetTrainerClassFromId(trainerId))
    {
    case TRAINER_CLASS_RIVAL_EARLY_FRLG:
    case TRAINER_CLASS_RIVAL_LATE_FRLG:
    case TRAINER_CLASS_CHAMPION_FRLG:
        return TRUE;
    default:
        return FALSE;
    }
}

// Swaps the rival's Kanto starter line for the same role and stage in the chosen region.
// Level, shininess, IVs and held item stay; moves are rebuilt from the new species' level-up list.
void RemapRivalStarterLineInParty(struct Pokemon *party, u16 trainerId)
{
    u32 region = GetRegion();
    if (region == MPFR_STARTERS_KANTO || !IsRivalTrainer(trainerId))
        return;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        u16 species = GetMonData(&party[i], MON_DATA_SPECIES);
        if (species == SPECIES_NONE)
            continue;
        for (u32 role = 0; role < 3; role++)
        {
            for (u32 stage = 0; stage < 3; stage++)
            {
                if (sStarterLines[MPFR_STARTERS_KANTO][role][stage] != species)
                    continue;
                u16 newSpecies = sStarterLines[region][role][stage];
                u32 level = GetMonData(&party[i], MON_DATA_LEVEL);
                u32 exp = gExperienceTables[gSpeciesInfo[newSpecies].growthRate][level];
                SetMonData(&party[i], MON_DATA_SPECIES, &newSpecies);
                SetMonData(&party[i], MON_DATA_EXP, &exp);
                SetMonData(&party[i], MON_DATA_NICKNAME, GetSpeciesName(newSpecies));
                GiveMonInitialMoveset(&party[i]);
                CalculateMonStats(&party[i]);
                goto next;
            }
        }
    next:;
    }
}

// Story rival fights (user's three-generation templates, 2026-12-09): Johto and Hoenn players fight
// their own rival teams. Scripts keep the Kanto trainer ids and their defeat flags.
static const struct { u16 kanto; u16 regional[2]; } sMpfrRivalRegionParties[] =
{
    { TRAINER_RIVAL_OAKS_LAB_CHARMANDER, { TRAINER_RIVAL_OAKS_LAB_TYPHLOSION, TRAINER_RIVAL_OAKS_LAB_BLAZIKEN } },
    { TRAINER_RIVAL_OAKS_LAB_BULBASAUR, { TRAINER_RIVAL_OAKS_LAB_MEGANIUM, TRAINER_RIVAL_OAKS_LAB_SCEPTILE } },
    { TRAINER_RIVAL_OAKS_LAB_SQUIRTLE, { TRAINER_RIVAL_OAKS_LAB_FERALIGATR, TRAINER_RIVAL_OAKS_LAB_SWAMPERT } },
    { TRAINER_RIVAL_ROUTE22_EARLY_CHARMANDER, { TRAINER_RIVAL_ROUTE22_EARLY_TYPHLOSION, TRAINER_RIVAL_ROUTE22_EARLY_BLAZIKEN } },
    { TRAINER_RIVAL_ROUTE22_EARLY_BULBASAUR, { TRAINER_RIVAL_ROUTE22_EARLY_MEGANIUM, TRAINER_RIVAL_ROUTE22_EARLY_SCEPTILE } },
    { TRAINER_RIVAL_ROUTE22_EARLY_SQUIRTLE, { TRAINER_RIVAL_ROUTE22_EARLY_FERALIGATR, TRAINER_RIVAL_ROUTE22_EARLY_SWAMPERT } },
    { TRAINER_RIVAL_CERULEAN_CHARMANDER, { TRAINER_RIVAL_CERULEAN_TYPHLOSION, TRAINER_RIVAL_CERULEAN_BLAZIKEN } },
    { TRAINER_RIVAL_CERULEAN_BULBASAUR, { TRAINER_RIVAL_CERULEAN_MEGANIUM, TRAINER_RIVAL_CERULEAN_SCEPTILE } },
    { TRAINER_RIVAL_CERULEAN_SQUIRTLE, { TRAINER_RIVAL_CERULEAN_FERALIGATR, TRAINER_RIVAL_CERULEAN_SWAMPERT } },
    { TRAINER_RIVAL_SS_ANNE_CHARMANDER, { TRAINER_RIVAL_SS_ANNE_TYPHLOSION, TRAINER_RIVAL_SS_ANNE_BLAZIKEN } },
    { TRAINER_RIVAL_SS_ANNE_BULBASAUR, { TRAINER_RIVAL_SS_ANNE_MEGANIUM, TRAINER_RIVAL_SS_ANNE_SCEPTILE } },
    { TRAINER_RIVAL_SS_ANNE_SQUIRTLE, { TRAINER_RIVAL_SS_ANNE_FERALIGATR, TRAINER_RIVAL_SS_ANNE_SWAMPERT } },
    { TRAINER_RIVAL_POKEMON_TOWER_CHARMANDER, { TRAINER_RIVAL_POKEMON_TOWER_TYPHLOSION, TRAINER_RIVAL_POKEMON_TOWER_BLAZIKEN } },
    { TRAINER_RIVAL_POKEMON_TOWER_BULBASAUR, { TRAINER_RIVAL_POKEMON_TOWER_MEGANIUM, TRAINER_RIVAL_POKEMON_TOWER_SCEPTILE } },
    { TRAINER_RIVAL_POKEMON_TOWER_SQUIRTLE, { TRAINER_RIVAL_POKEMON_TOWER_FERALIGATR, TRAINER_RIVAL_POKEMON_TOWER_SWAMPERT } },
    { TRAINER_RIVAL_SILPH_CHARMANDER, { TRAINER_RIVAL_SILPH_TYPHLOSION, TRAINER_RIVAL_SILPH_BLAZIKEN } },
    { TRAINER_RIVAL_SILPH_BULBASAUR, { TRAINER_RIVAL_SILPH_MEGANIUM, TRAINER_RIVAL_SILPH_SCEPTILE } },
    { TRAINER_RIVAL_SILPH_SQUIRTLE, { TRAINER_RIVAL_SILPH_FERALIGATR, TRAINER_RIVAL_SILPH_SWAMPERT } },
    { TRAINER_RIVAL_ROUTE22_LATE_CHARMANDER, { TRAINER_RIVAL_ROUTE22_LATE_TYPHLOSION, TRAINER_RIVAL_ROUTE22_LATE_BLAZIKEN } },
    { TRAINER_RIVAL_ROUTE22_LATE_BULBASAUR, { TRAINER_RIVAL_ROUTE22_LATE_MEGANIUM, TRAINER_RIVAL_ROUTE22_LATE_SCEPTILE } },
    { TRAINER_RIVAL_ROUTE22_LATE_SQUIRTLE, { TRAINER_RIVAL_ROUTE22_LATE_FERALIGATR, TRAINER_RIVAL_ROUTE22_LATE_SWAMPERT } },
};

u16 MpfrGetRivalRegionPartyTrainerId(u16 trainerId)
{
    u32 region = GetRegion();
    if (region == MPFR_STARTERS_KANTO)
        return trainerId;
    for (u32 i = 0; i < ARRAY_COUNT(sMpfrRivalRegionParties); i++)
    {
        if (sMpfrRivalRegionParties[i].kanto == trainerId)
            return sMpfrRivalRegionParties[i].regional[region - 1];
    }
    return trainerId;
}
