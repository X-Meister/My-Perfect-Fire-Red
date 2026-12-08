#ifndef GUARD_BATTLE_FRONTIER_H
#define GUARD_BATTLE_FRONTIER_H

#include "data.h"

struct BattleFrontierTrainer
{
    u8 facilityClass;
    u8 filler1[3];
    u8 trainerName[PLAYER_NAME_LENGTH + 1];
    u16 speechBefore[EASY_CHAT_BATTLE_WORDS_COUNT];
    u16 speechWin[EASY_CHAT_BATTLE_WORDS_COUNT];
    u16 speechLose[EASY_CHAT_BATTLE_WORDS_COUNT];
    const u16 *monSet;
};

// Temporary storage for monIds of the opponent team
// during team generation in battle factory and similar facilities.
extern u16 gFrontierTempParty[MAX_FRONTIER_PARTY_SIZE];

extern const struct BattleFrontierTrainer *gFacilityTrainers;
extern const struct TrainerMon *gFacilityTrainerMons;
extern const struct BattleFrontierTrainer gBattleFrontierTrainers[];
extern const struct TrainerMon gBattleFrontierMons[];
extern const struct TrainerMon gMpfrTowerMons[];               // MPFR Battle Tower pool (tools/mpfr_tower_pool.py)
extern const u16 *const gMpfrTowerTrainerMonSets[];            // per frontier trainer id

void DoFacilityTrainerBattle(struct ScriptContext *ctx);
void FillFrontierTrainerParty(u8 monsCount);
void FillFrontierTrainersParties(u8 monsCount);
void PickRandomFacilityMons(struct FacilityMonGenerator *generator, u16 trainerId, u16 *dest);
void CreateFacilityMon(struct Pokemon *dst, struct FacilityMonGenerator *generator, u16 monIndex);


// MPFR Battle Legends (Tower Singles bosses)
bool32 MpfrTowerUsesLegends(void);
bool32 MpfrTowerLegendIsCynthia(void);
s32 MpfrTowerLegendForBattle(u32 battleNo);
enum TrainerPicID MpfrTowerLegendPic(s32 symbol);
u16 MpfrTowerLegendGfx(s32 symbol);
void MpfrTowerLegendName(s32 symbol, u8 *dst);
void MpfrCreateTowerLegendParty(s32 symbol, u32 level, u32 otId);
bool32 MpfrIsMultiLegend(u16 trainerId);
void MpfrMultiLegendText(u8 whichText, u16 trainerId);
void MpfrCreateMultiLegendParty(u16 trainerId, u32 trainer, u32 level);
u16 MpfrTowerPartnerGfx(u16 trainerId);
void MpfrTowerScalePartnerParty(void);
void MpfrTowerBufferPartner(void);
void MpfrTowerSetMultiPartner(void);
void MpfrTowerMultiLegendNext(void);

#endif // GUARD_BATTLE_FRONTIER_H
