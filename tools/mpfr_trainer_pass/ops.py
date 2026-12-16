# Paradox Kanto trainer pass, as decided by Jesus on 2026-12-15.
# Source: https://claude.ai/artifact/5rwPEBQhJi86wFTaweZCvQ (DECIDED lines only).
#
# ('swap', trainer, old species, new species, level, ability or None, [moves])
#     moves are the plan's; a trailing '+' fills the rest (up to 4) with the latest level-up moves.
# ('move', trainer, species, old move, new move)
# ('moves', trainer, species, [full move list])
# ('level', trainer, species, old level, new level)

OPS = [
    # --- Section 1: Viridian Forest ---
    ('swap', 'BUG_CATCHER_RICK', 'Wurmple', 'Caterpie', 6, 'Shield Dust', ['Tackle', 'String Shot']),
    ('swap', 'BUG_CATCHER_DOUG', 'Kakuna', 'Spinarak', 8, 'Swarm', ['Poison Sting', 'String Shot', 'Absorb', 'Infestation']),
    ('swap', 'BUG_CATCHER_SAMMY', 'Metapod', 'Paras', 8, 'Effect Spore', ['Scratch', 'Stun Spore']),
    ('swap', 'BUG_CATCHER_ANTHONY', 'Nincada', 'Venonat', 8, 'Compound Eyes', ['Tackle', 'Disable', 'Supersonic']),
    ('swap', 'BUG_CATCHER_CHARLIE', 'Spinarak', 'Volbeat', 9, 'Swarm', ['Tackle', 'Double Team', 'Confuse Ray']),
    ('moves', 'BUG_CATCHER_CHARLIE', 'Beautifly', ['Gust', 'Tackle', 'String Shot', 'Poison Sting']),
    # --- Route 3 ---
    ('swap', 'LASS_SALLY', 'Nidoran-F', 'Igglybuff', 11, 'Cute Charm', ['Pound', 'Sing', 'Copycat', 'Sweet Kiss']),
    ('swap', 'BUG_CATCHER_GREG', 'Seedot', 'Nincada', 11, 'Compound Eyes', ['Scratch', 'Sand Attack', 'Harden', 'False Swipe']),
    ('move', 'BUG_CATCHER_COLTON', 'Ledyba', 'Light Screen', 'Comet Punch'),
    ('move', 'BUG_CATCHER_COLTON', 'Butterfree', 'Struggle Bug', 'Bug Bite'),
    ('swap', 'YOUNGSTER_BEN', 'Nidoran-M', 'Ekans', 11, 'Intimidate', ['Wrap', 'Leer', 'Poison Sting', 'Bite']),
    ('move', 'YOUNGSTER_BEN', 'Zigzagoon', 'Headbutt', 'Covet'),
    # --- Mt. Moon ---
    ('swap', 'LASS_IRIS', 'Skitty', 'Cleffa', 12, 'Cute Charm', ['Pound', 'Sing', 'Copycat', 'Sweet Kiss']),
    ('swap', 'BUG_CATCHER_ROBBY', 'Kakuna', 'Pineco', 11, 'Sturdy', ['Tackle', 'Protect', 'Self-Destruct', 'Bug Bite']),
    ('swap', 'BUG_CATCHER_KENT', 'Paras', 'Nincada', 12, 'Compound Eyes', ['Scratch', 'Sand Attack', 'Harden', 'False Swipe']),
    ('moves', 'BUG_CATCHER_KENT', 'Venonat', ['Tackle', 'Disable', 'Supersonic', 'Confusion']),
    ('moves', 'LASS_MIRIAM', 'Budew', ['Absorb', 'Growth', 'Stun Spore', 'Worry Seed']),
    ('move', 'YOUNGSTER_JOSH', 'Zubat', 'Bite', 'Mean Look'),
    ('move', 'YOUNGSTER_JOSH', 'Zigzagoon', 'Headbutt', 'Covet'),
    ('level', 'YOUNGSTER_JOSH', 'Sentret', 12, 13),
    ('swap', 'HIKER_MARCOS', 'Onix', 'Sudowoodo', 12, 'Sturdy', ['Rock Throw', 'Flail', 'Fake Tears', 'Block']),
    ('swap', 'SUPER_NERD_MIGUEL', 'Voltorb', 'Pichu', 13, 'Static', ['Thunder Shock', 'Play Nice', 'Sweet Kiss', 'Nuzzle']),
    ('swap', 'SUPER_NERD_MIGUEL', 'Magnemite', 'Geodude-Alola', 13, 'Magnet Pull', ['Tackle', 'Charge', 'Rollout', 'Spark']),
    ('move', 'SUPER_NERD_MIGUEL', 'Mawile', 'Fake Tears', 'Sweet Scent'),
    # Mt. Moon Rockets (Rocket pool kept, move fixes only)
    ('move', 'TEAM_ROCKET_GRUNT', 'Zubat', 'Bite', 'Wing Attack'),
    ('move', 'TEAM_ROCKET_GRUNT_4', 'Carvanha', 'Bite', 'Poison Fang'),
    ('move', 'TEAM_ROCKET_GRUNT_4', 'Rattata-Alola', 'Hyper Fang', 'Pursuit'),
    ('move', 'ROCKET_JESSIE_MT_MOON', 'Meowth', 'Bite', 'Pay Day'),
    ('moves', 'ROCKET_JAMES_MT_MOON', 'Magikarp', ['Splash']),
    # --- Section 2 ---
    ('swap', 'LASS_RELI', 'Nidorina', 'Budew', 16, 'Poison Point', ['Mega Drain', 'Leech Seed', 'Magical Leaf', 'Stun Spore']),
    ('swap', 'LASS_RELI', 'Nidorino', 'Mareep', 16, 'Static', ['+']),
    ('swap', 'CAMPER_ETHAN', 'Vigoroth', 'Wynaut', 18, 'Shadow Tag', ['Encore', 'Counter', 'Mirror Coat']),
    ('swap', 'HIKER_FRANKLIN', 'Machop', 'Trapinch', 15, 'Arena Trap', ['Sand Attack', 'Bite', 'Mud-Slap', 'Astonish']),
    ('swap', 'HIKER_NOB', 'Machop', 'Phanpy', 13, 'Pickup', ['Defense Curl', 'Rollout', 'Encore', 'Tackle']),
    ('swap', 'HIKER_WAYNE', 'Nosepass', 'Aron', 17, 'Sturdy', ['Iron Defense', 'Rest', 'Metal Claw', 'Rock Tomb']),
    ('swap', 'HIKER_WAYNE', 'Onix', 'Sudowoodo', 17, 'Rock Head', ['Block', 'Rock Throw', 'Rest', 'Flail']),
    ('swap', 'YOUNGSTER_DAN', 'Psyduck', 'Chingling', 17, 'Levitate', ['Yawn', 'Disable', 'Confusion', 'Astonish']),
    ('move', 'YOUNGSTER_JOEY', 'Spearow', 'Feint Attack', 'Assurance'),
    ('move', 'YOUNGSTER_JOEY', 'Furret', 'Tackle', 'Scratch'),
    # --- Section 3 ---
    ('swap', 'YOUNGSTER_TYLER', 'Nidorino', 'Zangoose', 21, 'Immunity', ['Slash', 'Hone Claws', 'Quick Attack', 'Fury Cutter']),
    ('move', 'YOUNGSTER_TYLER', 'Fearow', 'Feint Attack', 'Assurance'),
    ('swap', 'SAILOR_TREVOR', 'Machop', 'Lombre', 20, 'Swift Swim', ['Water Gun', 'Fake Out', 'Mega Drain', 'Leech Seed']),
    ('swap', 'SAILOR_DYLAN', 'Machop', 'Marill', 21, 'Huge Power', ['+']),
    ('swap', 'SAILOR_EDMOND', 'Machop', 'Wooper-Paldea', 21, 'Water Absorb', ['Mud Shot', 'Poison Tail', 'Yawn', 'Toxic Spikes']),
    # --- Section 4 ---
    ('swap', 'GAMER_HUGO', 'Voltorb', 'Pineco', 22, 'Sturdy', ['Explosion', '+']),
    ('swap', 'GAMER_DIRK', 'Voltorb', 'Loudred', 23, 'Soundproof', ['Echoed Voice', 'Stomp', 'Bite', 'Screech']),
    ('swap', 'ENGINEER_BERNIE', 'Voltorb', 'Electrike', 22, 'Static', ['Thunder Wave', '+']),
    ('swap', 'YOUNGSTER_DILLON', 'Nidorino', 'Raticate-Alola', 22, 'Hustle', ['+']),
    ('swap', 'YOUNGSTER_DILLON', 'Nidorina', 'Roselia', 22, 'Poison Point', ['+']),
    ('swap', 'PICNICKER_CAITLIN', 'Plusle', 'Pikachu', 25, 'Lightning Rod', ['+']),
    ('swap', 'HIKER_BRICE', 'Nosepass', 'Dugtrio', 26, 'Arena Trap', ['+']),
    ('swap', 'HIKER_ALAN', 'Machop', 'Rhyhorn', 24, 'Rock Head', ['+']),
    # Plan says "Teddiursa 28 (Guts)"; Teddiursa has no Guts in the build, Quick Feet is its status-boost ability
    ('swap', 'HIKER_TRENT', 'Machoke', 'Teddiursa', 28, 'Quick Feet', ['+']),
    ('swap', 'POKEMANIAC_ASHTON', 'Kecleon', 'Baltoy', 26, 'Levitate', ['Cosmic Power', 'Psybeam', 'Rapid Spin', 'Mud-Slap']),
    # --- Section 5 ---
    ('swap', 'GAMER_STAN', 'Poliwhirl', 'Flaaffy', 28, 'Static', ['Thunder', '+']),
    ('move', 'GAMER_STAN', 'Lombre', 'Astonish', 'Rain Dance'),  # Poliwhirl was the rain setter
    ('swap', 'LASS_MEGAN', 'Xatu', 'Kadabra', 27, 'Magic Guard', ['Psybeam', 'Recover', 'Reflect', 'Disable']),
    ('swap', 'BIKER_JAREN', 'Seviper', 'Arbok', 28, 'Intimidate', ['Glare', 'Bite', 'Acid Spray', 'Screech']),
    # --- Section 6 ---
    ('swap', 'BIRD_KEEPER_PERRY', 'Dodrio', 'Farfetchd', 31, None, ['Swift', 'Air Slash', 'Agility', 'Sand Attack']),
    ('swap', 'BIRD_KEEPER_ROBERT', 'Xatu', 'Pelipper', 32, None, ['Tailwind', 'Water Pulse', 'Wing Attack', 'Supersonic']),
    ('move', 'BIRD_KEEPER_ROBERT', 'Fearow', 'Feint Attack', 'Assurance'),
    ('move', 'PICNICKER_SUSIE', 'Delcatty', 'Assist', 'Copycat'),
    ('move', 'PICNICKER_SUSIE', 'Delcatty', 'Feint Attack', 'Sucker Punch'),
    ('move', 'BIRD_KEEPER_MITCH', 'Fearow', 'Feint Attack', 'Assurance'),
    ('swap', 'BIRD_KEEPER_BECK', 'Dodrio', 'Fearow', 32, None, ['Aerial Ace', 'Drill Run', 'Agility', 'Leer']),
    ('move', 'BIRD_KEEPER_MARLON', 'Murkrow', 'Feint Attack', 'Sucker Punch'),
    ('swap', 'BIRD_KEEPER_DONALD', 'Xatu', 'Noctowl', 33, None, ['Hypnosis', 'Air Slash', 'Extrasensory', 'Reflect']),
    ('move', 'PICNICKER_YAZMIN', 'Nuzleaf', 'Feint Attack', 'Sucker Punch'),
    ('move', 'BIRD_KEEPER_CHESTER', 'Fearow', 'Feint Attack', 'Assurance'),
    ('swap', 'BIRD_KEEPER_EDWIN', 'Dodrio', 'Skarmory', 33, None, ['Drill Peck', 'Swift', 'Rest', 'Agility']),
    # --- Section 7 ---
    ('swap', 'CUE_BALL_ISAIAH', 'Kangaskhan', 'Loudred', 33, 'Scrappy', ['Hyper Voice', 'Brick Break', 'Stomp', 'Bite']),
    ('swap', 'BIKER_JAXON', 'Slugma', 'Ponyta', 34, 'Flame Body', ['Flame Charge', 'Stomp', 'Take Down', 'Will-O-Wisp']),
    ('move', 'BIKER_NIKOLAS', 'Absol', 'Feint Attack', 'Night Slash'),
    ('move', 'BIRD_KEEPER_JACOB', 'Fearow', 'Feint Attack', 'Assurance'),
    # --- Sections 8, 11, 12 ---
    ('move', 'TEAM_ROCKET_GRUNT_29', 'Cacturne', 'Feint Attack', 'Payback'),
    ('move', 'TEAM_ROCKET_GRUNT_36', 'Honchkrow', 'Feint Attack', 'Night Slash'),
    ('move', 'BIKER_GOON_3', 'Absol', 'Feint Attack', 'Night Slash'),
    ('move', 'COOLTRAINER_CAROLINE', 'Umbreon', 'Feint Attack', 'Foul Play'),
    # --- Leaders, boss, rival ---
    ('move', 'LEADER_LT_SURGE', 'Voltorb-Hisui', 'Shock Wave', 'Electro Ball'),
    ('move', 'LEADER_ERIKA', 'Vulpix', 'Solar Beam', 'Weather Ball'),
    ('move', 'LEADER_BLAINE', 'Arcanine-Hisui', 'High Horsepower', 'Wild Charge'),
    ('move', 'BOSS_GIOVANNI', 'Rhyhorn', 'Bite', 'Crunch'),
    ('move', 'RIVAL_POKEMON_TOWER_CHARMANDER', 'Nuzleaf', 'Feint Attack', 'Sucker Punch'),
    # Lairon Lv22 (Aron evolves at 32). Decided for the Charmander team; the same Lairon is on the other two.
    ('swap', 'RIVAL_POKEMON_TOWER_CHARMANDER', 'Lairon', 'Aron', 22, 'KEEP', 'KEEP'),
    ('swap', 'RIVAL_POKEMON_TOWER_SQUIRTLE', 'Lairon', 'Aron', 22, 'KEEP', 'KEEP'),
    ('swap', 'RIVAL_POKEMON_TOWER_BULBASAUR', 'Lairon', 'Aron', 22, 'KEEP', 'KEEP'),
]
