#ifndef GUARD_MOVE_RELEARNER_H
#define GUARD_MOVE_RELEARNER_H

#include "constants/move_relearner.h"

void TeachMoveRelearnerMove(void);
void MoveRelearnerShowHideHearts(s32 move);
void MoveRelearnerShowHideCategoryIcon(s32);
void CB2_InitLearnMove(void);
bool32 CanBoxMonRelearnMoves(struct BoxPokemon *boxMon, enum MoveRelearnerStates state);
bool32 HasMoveToRelearn(struct BoxPokemon *boxMon, enum MoveRelearnerStates state);

extern enum MoveRelearnerStates gMoveRelearnerState;
extern enum RelearnMode gRelearnMode;
extern u8 gMpfrUpstairsTutor;

u32 MpfrUpstairsMovePrice(enum Move move);
u32 GetMpfrUpstairsMoves(struct BoxPokemon *mon, u16 *moves);
bool32 MpfrUpstairsIsPaid(enum Move move);
void MpfrUpstairsSetPaid(enum Move move);

// MPFR note 54: src/mpfr_tutor_menu.c (MPFR_TUTOR_* in constants/move_relearner.h)
extern u8 gMpfrTutorKind;
bool32 MpfrPCTutorHasMoves(struct BoxPokemon *mon);

#endif //GUARD_MOVE_RELEARNER_H
