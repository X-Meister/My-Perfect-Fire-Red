#ifndef GUARD_MPFR_NUZLOCKE_H
#define GUARD_MPFR_NUZLOCKE_H

// My Perfect Fire Red note 58: HARD mode = Nuzlocke rules, enforced by the game until the Hall of Fame.
// Rules: fainted party Pokemon are moved to the locked FALLEN box; only the first wild Pokemon met in each
// area can be caught (dupes clause: already-owned families don't count; shiny clause: shinies always can);
// forced nicknames; Set battle style; no badge stat boosts; level cap = next Gym Leader's ace; no bag items
// in battle except Poke Balls; no revives; whiteout = run over (rules switch off); autosave after every battle.

#define MPFR_NUZLOCKE_BOX (TOTAL_BOXES_COUNT - 1)

bool32 MpfrNuzlockeActive(void);
u32 MpfrNuzlockeLevelCap(void);
void MpfrNuzlockeInitNewGame(void);
void MpfrNuzlockeOnWildBattleStart(void);
u32 MpfrNuzlockeBallBlockReason(u32 battler); // 0 = can catch, 1 = area used, 2 = duplicate family
bool32 MpfrNuzlockeAnyCatchAllowed(void);
void MpfrNuzlockeOnBattleEnd(void);
void MpfrNuzlockeExemptNextWhiteOut(void);
void MpfrNuzlockeOnWhiteOut(void);
bool32 MpfrNuzlockeBoxLocked(u32 boxId);
bool32 MpfrNuzlockeIsReviveItem(u32 itemId);
bool32 MpfrNuzlockeStartPendingScript(void);
// specials
void MpfrNuzlockePendingKind(void);
void MpfrNuzlockeBufferFallen(void);
void MpfrNuzlockeAutosave(void);

#endif // GUARD_MPFR_NUZLOCKE_H
