#pragma once
#include <vector>
#include <string>

struct WorldLevel {
    int levelID;
    float x, y;
    int order;
    std::string authorName;
    int accountID;
    int userID;
};

struct World {
    std::string title;
    std::string desc;
    std::string audio;
    std::vector<WorldLevel> levels;
};

inline std::vector<WorldLevel> getWorldLevels(float width, float height, int worldNum) {
    // WORLD 1: AUTO (1 Sao - Rated, khong secret way)
    if (worldNum == 1) return {
        {3150,      width * 0.25f, height * 0.80f - 60.f, 1, "Jax", 0, 0},
        {46355,     width * 0.25f, height * 0.65f - 60.f, 2, "Jax", 0, 0},
        {171416,    width * 0.35f, height * 0.55f - 60.f, 3, "geometry dash", 0, 0},
        {184954,    width * 0.45f, height * 0.50f - 60.f, 4, "geometry dash", 0, 0},
        {86789,     width * 0.55f, height * 0.52f - 60.f, 5, "99geometrydash", 0, 0},
        {86051,     width * 0.65f, height * 0.60f - 60.f, 6, "Lyod", 0, 0},
        {87892,     width * 0.72f, height * 0.70f - 60.f, 7, "xStep", 0, 0},
        {79604,     width * 0.65f, height * 0.80f - 60.f, 8, "Partition", 0, 0},
        {63029657,  width * 0.57f, height * 0.70f - 40.f, 9, "Incidius", 0, 0},
        {63775536,  width / 2, height / 2, 10, "Alphalaneous", 0, 0}
    };
    // WORLD 2: EASY (2 Sao - Rated, sieu de cho nguoi moi)
    if (worldNum == 2) return {
        {6508283,   width * 0.25f, height * 0.75f, 1, "DiMaViKuLov26", 0, 0}, // ReTraY
        {58977211,  width * 0.50f, height * 0.75f, 2, "BranSilver", 0, 0},    // thespikeisoverthere
        {50978,     width * 0.75f, height * 0.75f, 3, "MasK463", 0, 0},       // Rainforest
        {52128,     width * 0.25f, height * 0.65f, 4, "Player", 0, 0},
        {84592,     width * 0.50f, height * 0.65f, 5, "Supermoon", 0, 0},
        {84490909,  width * 0.75f, height * 0.65f, 6, "Creator", 0, 0},
        {87603467,  width * 0.25f, height * 0.55f, 7, "Creator", 0, 0},
        {35844907,  width * 0.50f, height * 0.55f, 8, "Creator", 0, 0},
        {2519,      width * 0.75f, height * 0.55f, 9, "Jax", 0, 0},
        {122206,    width * 0.43f, height * 0.45f, 10, "Jax", 0, 0},
        {6508283,   width * 0.53f, height * 0.35f, 11, "DiMaViKuLov26", 0, 0}
    };
    // WORLD 3: NORMAL (3 Sao - Rated, nhip cham de doc duong)
    if (worldNum == 3) return {
        {11940,     width * 0.12f, height * 0.28f, 1, "Cody", 0, 0},          // Level Easy
        {53303,     width * 0.28f, height * 0.18f, 2, "Player", 0, 0},
        {57579,     width * 0.44f, height * 0.18f, 3, "Player", 0, 0},
        {57901,     width * 0.60f, height * 0.18f, 4, "1029", 0, 0},
        {15803396,  width * 0.76f, height * 0.18f, 5, "ItsJerry4vn", 0, 0},
        {94839309,  width * 0.88f, height * 0.28f, 6, "Creator", 0, 0},
        {72969958,  width * 0.50f, height * 0.50f, 7, "Creator", 0, 0}
    };
    // WORLD 4: HARD (4-5 Sao - Rated, vua suc cho nguoi moi)
    if (worldNum == 4) return {
        {1642022,   width * 0.22f, height * 0.80f, 1, "Creator Cloud", 0, 0},
        {28179535,  width * 0.38f, height * 0.80f, 2, "ArturoChavez", 0, 0},
        {4567195,   width * 0.62f, height * 0.80f, 3, "Metronic", 0, 0},
        {57651,     width * 0.78f, height * 0.80f, 4, "KSB", 0, 0},
        {15801329,  width * 0.22f, height * 0.65f, 5, "StiwardGD12", 0, 0},
        {27732941,  width * 0.38f, height * 0.65f, 6, "Nicki1202", 0, 0},
        {20635816,  width * 0.62f, height * 0.65f, 7, "Berkoo", 0, 0},
        {4585670,   width * 0.78f, height * 0.65f, 8, "Jeyzor", 0, 0},
        {68265955,  width * 0.22f, height * 0.50f, 9, "Creator", 0, 0},
        {33295231,  width * 0.38f, height * 0.50f, 10, "Creator", 0, 0},
        {1642022,   width * 0.62f, height * 0.50f, 11, "Creator Cloud", 0, 0},
        {28179535,  width * 0.78f, height * 0.50f, 12, "ArturoChavez", 0, 0},
        {4567195,   width * 0.50f, height * 0.35f, 13, "Metronic", 0, 0},
        {27732941,  width * 0.50f, height * 0.12f, 14, "Nicki1202", 0, 0}
    };
    // WORLD 5: HARDER (6-7 Sao - Rated)
    if (worldNum == 5) return {
        {77654,     width * 0.50f, height * 0.20f, 1, "ProLevel2", 0, 0},
        {77879,     width * 0.72f, height * 0.34f, 2, "IIINePtunEIII", 0, 0},
        {4573693,   width * 0.78f, height * 0.56f, 3, "Xstar7", 0, 0},
        {4573866,   width * 0.60f, height * 0.72f, 4, "RoXion", 0, 0},
        {4582304,   width * 0.32f, height * 0.72f, 5, "RedyBally", 0, 0},
        {95727598,  width * 0.18f, height * 0.45f, 6, "KMJFIRE", 0, 0},
        {53884,     width * 0.50f, height * 0.50f, 7, "IAmCody", 0, 0}
    };
    // WORLD 6: INSANE (8-9 Sao - Rated, nhung map Insane de nhat)
    if (worldNum == 6) return {
        {471354,    width * 0.20f, height * 0.60f, 1, "Geometry God", 0, 0},
        {87960,     width * 0.80f, height * 0.55f, 2, "IIINePtunEIII", 0, 0},
        {116806,    width * 0.65f, height * 0.40f, 3, "IIINePtunEIII", 0, 0},
        {278956,    width * 0.30f, height * 0.35f, 4, "IIINePtunEIII", 0, 0},
        {79275,     width * 0.75f, height * 0.30f, 5, "IIINePtunEIII", 0, 0},
        {49229,     width * 0.50f, height * 0.65f, 6, "FunnyGame", 0, 0},
        {4584896,   width * 0.35f, height * 0.50f, 7, "SilverSoul", 0, 0},
        {86108,     width * 0.60f, height * 0.25f, 8, "tunar98", 0, 0},
        {94150269,  width * 0.25f, height * 0.25f, 9, "bombre", 0, 0}
    };
    // WORLD 7: EASY DEMON (10 Sao - Rated, Easy Demon nhap mon de nhat)
    if (worldNum == 7) return {
        {13519,     width * 0.88f, height * 0.25f, 1, "Jax", 0, 0},           // The Nightmare
        {55520,     width * 0.75f, height * 0.35f, 2, "timeless real", 0, 0}, // THE LIGHTNING ROAD
        {57730,     width * 0.66f, height * 0.45f, 3, "Jax", 0, 0},           // Super Cycles
        {128665322, width * 0.55f, height * 0.55f, 4, "ratliffigd", 0, 0},    // red alert
        {107968410, width * 0.44f, height * 0.65f, 5, "SulphurXIV", 0, 0},    // Lonely Path
        {95484955,  width * 0.33f, height * 0.75f, 6, "Ghotstav", 0, 0},      // Petal Patch
        {125075242, width * 0.22f, height * 0.85f, 7, "Subwoofer", 0, 0},     // Space Invaders
        {1908735,   width * 0.35f, height * 0.38f, 8, "Jax", 0, 0}            // Project J
    };
    // WORLD 8: MEDIUM DEMON (10 Sao - Rated, gioi han toi Medium Demon de tho)
    if (worldNum == 8) return {
        {79939,     width * 0.20f, height * 0.86f, 1, "IRabb2tI", 0, 0},      // Parallel World
        {83444471,  width * 0.50f, height * 0.70f, 2, "100foxes", 0, 0},      // WELL RESTED
        {43456527,  width * 0.80f, height * 0.86f, 3, "Sminx", 0, 0},         // Sakupen Egg
        {26681070,  width * 0.86f, height * 0.70f, 4, "Serponge", 0, 0},      // VeritY
        {34085027,  width * 0.76f, height * 0.50f, 5, "Motleyorc", 0, 0},     // B
        {56665902,  width * 0.76f, height * 0.30f, 6, "Xender Game", 0, 0},   // Ultra Violence
        {18130129,  width * 0.80f, height * 0.14f, 7, "Caustic", 0, 0},       // Lonely Travel
        {63110996,  width * 0.50f, height * 0.14f, 8, "SirHadoken", 0, 0},    // Boom Slayer
        {14957499,  width * 0.20f, height * 0.14f, 9, "ZenthicAlpha", 0, 0},  // Reanimation
        {43456527,  width * 0.14f, height * 0.30f, 10, "Sminx", 0, 0},
        {26681070,  width * 0.24f, height * 0.50f, 11, "Serponge", 0, 0},
        {34085027,  width * 0.14f, height * 0.70f, 12, "Motleyorc", 0, 0},
        {56665902,  width * 0.50f, height * 0.50f, 13, "Xender Game", 0, 0}
    };
    return {};
}

inline std::vector<World> getWorlds(float width, float height) {
    return {
        {
            "W1 - Auto Genesis",
            "Relax and enjoy the rhythm (Auto 1*)",
            "TinyGroove.mp3"_spr,
            getWorldLevels(width, height, 1)
        },
        {
            "W2 - Breeze Plains",
            "Your first jumps (Easy 2*)",
            "TinyGroove.mp3"_spr,
            getWorldLevels(width, height, 2)
        },
        {
            "W3 - Steady Path",
            "Building your timing (Normal 3*)",
            "TinyGroove.mp3"_spr,
            getWorldLevels(width, height, 3)
        },
        {
            "W4 - Rising Hills",
            "A step up in speed (Hard 4*-5*)",
            "TinyGroove.mp3"_spr,
            getWorldLevels(width, height, 4)
        },
        {
            "W5 - Fierce Canyon",
            "Test your reflexes (Harder 6*-7*)",
            "TinyGroove.mp3"_spr,
            getWorldLevels(width, height, 5)
        },
        {
            "W6 - Storm Fortress",
            "Fast-paced challenges (Insane 8*-9*)",
            "TinyGroove.mp3"_spr,
            getWorldLevels(width, height, 6)
        },
        {
            "W7 - Demon Gate",
            "Your first Demon trials (Easy Demon)",
            "TinyGroove.mp3"_spr,
            getWorldLevels(width, height, 7)
        },
        {
            "W8 - Abyssal Core",
            "The final Medium Demon showdown!",
            "TinyGroove.mp3"_spr,
            getWorldLevels(width, height, 8)
        }
    };
}
