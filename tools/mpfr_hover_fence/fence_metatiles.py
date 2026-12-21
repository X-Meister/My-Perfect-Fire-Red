# MPFR note 68: metatiles the Hover Bike floats over (low fences, hedges, bushes).
# Keyed by tileset directory under data/tilesets/. Ids are tileset-local
# (secondary ids minus 640). Run apply.py to stamp MB_MPFR_HOVER_FENCE into
# each tileset's metatile_attributes.bin (behavior bits 0-8, other bits kept).
FENCE = {
    'primary/general_frlg': [5, 214, 215, 222, 223, 230, 231, 232, 233, 234, 236, 237, 238, 239, 240, 241, 242, 243,
                             244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 317, 318, 319, 326, 333,
                             18, 26, 551],
    'secondary/viridian_city_frlg': [645, 646, 647, 653],
    'secondary/pewter_city_frlg': [640, 641, 642],
    'secondary/cerulean_city_frlg': [648, 649, 675, 676, 677, 678, 743],
    'secondary/vermilion_city_frlg': [648, 649],
    'secondary/lavender_town_frlg': [736, 822, 823, 830, 831, 844],
    'secondary/celadon_city_frlg': [803, 805, 811, 813, 814, 815, 819, 821, 822, 823, 851, 852],
    'secondary/fuchsia_city_frlg': [671, 730, 734, 776, 777, 778, 822, 823],
    'secondary/saffron_city_frlg': [776, 777, 778, 799, 800, 802, 803, 808, 792, 793, 794, 796, 797, 798, 805, 806,
                                    809, 810, 813, 814, 816, 817, 818, 837, 838, 839],
    'secondary/indigo_plateau_frlg': [763, 764, 765],
    'secondary/sevii_islands_123_frlg': [792, 793, 794, 795, 804, 806, 807, 809, 810, 811, 813, 814, 824, 827],
    'secondary/sevii_islands_45_frlg': [641, 642, 643, 644, 645, 703, 708, 709, 752, 753, 754, 763, 764, 765, 766, 767],
    'secondary/sevii_islands_67_frlg': [776, 779, 843, 844, 845, 846, 860],
}
