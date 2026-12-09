// My Perfect Fire Red: Yellow Legacy-style gym scaling data.
//
// For each gym whose order can change, the game counts the badges the player
// holds when the battle starts (not counting this gym's own badge). That count
// picks a "slot": 0 other badges = 1st gym, 3 other badges = 4th gym, etc.
//
// 1. Level scaling (default): the leader's Pokemon get
//    sGymAceLevelBySlot[slot] - sGymAceLevelBySlot[vanillaSlot] levels added;
//    gym trainers get the same when the gym comes later than vanilla, and are
//    multiplied by slotAce / vanillaAce (rounded) when it comes earlier.
//    In the vanilla order nothing changes.
// 2. Team override (optional): set leaderTeams[slot] to another trainer ID from
//    trainers_frlg.party to replace the leader's whole team for that slot. The
//    leader keeps its own name, flags, rewards and dialogue; only the party is
//    taken from the override. Overrides are not level-scaled.

// Ace level of the gym leader in each badge slot (1st..8th gym).
// Placeholder curve until the Stage 3 level curve is designed.
static const u8 sGymAceLevelBySlot[NUM_BADGES] = { 14, 21, 26, 32, 38, 43, 47, 50 };

struct BadgeScaledGym
{
    u16 leader;
    u16 badgeFlag;
    u8 vanillaSlot; // 0-based
    u16 leaderTeams[NUM_BADGES]; // per slot, 0 = use the leader's own team (level-scaled)
    u16 gymTrainers[8]; // 0-terminated
};

static const struct BadgeScaledGym sBadgeScaledGyms[] =
{
    {
        .leader = TRAINER_LEADER_LT_SURGE,
        .badgeFlag = FLAG_BADGE03_GET,
        .vanillaSlot = 2,
        .gymTrainers = { TRAINER_ENGINEER_BAILY, TRAINER_GENTLEMAN_TUCKER, TRAINER_SAILOR_DWAYNE },
    },
    {
        .leader = TRAINER_LEADER_ERIKA,
        .badgeFlag = FLAG_BADGE04_GET,
        .vanillaSlot = 3,
        .leaderTeams = { [4] = TRAINER_LEADER_ERIKA_SLOT5, [5] = TRAINER_LEADER_ERIKA_SLOT6, [6] = TRAINER_LEADER_ERIKA_SLOT6, [7] = TRAINER_LEADER_ERIKA_SLOT6 },
        .gymTrainers = { TRAINER_BEAUTY_BRIDGET, TRAINER_BEAUTY_LORI, TRAINER_BEAUTY_TAMIA, TRAINER_COOLTRAINER_MARY,
                         TRAINER_LASS_KAY, TRAINER_LASS_LISA, TRAINER_PICNICKER_TINA },
    },
    {
        .leader = TRAINER_LEADER_KOGA,
        .badgeFlag = FLAG_BADGE05_GET,
        .vanillaSlot = 4,
        .leaderTeams = { [5] = TRAINER_LEADER_KOGA_SLOT6, [6] = TRAINER_LEADER_KOGA_SLOT6, [7] = TRAINER_LEADER_KOGA_SLOT6 },
        .gymTrainers = { TRAINER_JUGGLER_KAYDEN, TRAINER_JUGGLER_KIRK, TRAINER_JUGGLER_NATE, TRAINER_JUGGLER_SHAWN,
                         TRAINER_TAMER_EDGAR, TRAINER_TAMER_PHIL },
    },
    {
        .leader = TRAINER_LEADER_SABRINA,
        .badgeFlag = FLAG_BADGE06_GET,
        .vanillaSlot = 5,
        .leaderTeams = { [0] = TRAINER_LEADER_SABRINA_SLOT5, [1] = TRAINER_LEADER_SABRINA_SLOT5, [2] = TRAINER_LEADER_SABRINA_SLOT5, [3] = TRAINER_LEADER_SABRINA_SLOT5, [4] = TRAINER_LEADER_SABRINA_SLOT5 },
        .gymTrainers = { TRAINER_CHANNELER_AMANDA, TRAINER_CHANNELER_STACY, TRAINER_CHANNELER_TASHA, TRAINER_PSYCHIC_CAMERON,
                         TRAINER_PSYCHIC_JOHAN, TRAINER_PSYCHIC_PRESTON, TRAINER_PSYCHIC_TYRON },
    },
    {
        .leader = TRAINER_LEADER_BLAINE,
        .badgeFlag = FLAG_BADGE07_GET,
        .vanillaSlot = 6,
        .gymTrainers = { TRAINER_BURGLAR_DUSTY, TRAINER_BURGLAR_QUINN, TRAINER_BURGLAR_RAMON, TRAINER_SUPER_NERD_AVERY,
                         TRAINER_SUPER_NERD_DEREK, TRAINER_SUPER_NERD_ERIK, TRAINER_SUPER_NERD_ZAC },
    },
};
