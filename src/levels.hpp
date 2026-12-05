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

inline std::vector<WorldLevel> getWorldLevels(float width, float height, int worldNum) {
    // WORLD 1: AUTO (1 Sao - 100% map từ Auto Pack & Daily Auto của RobTop, đã xóa sạch Auto Dry Out)
    if (worldNum == 1) return {
        {3150,      width * 0.25f, height * 0.80f - 60.f, 1, "Jax", 0, 0},
        {46355,     width * 0.25f, height * 0.65f - 60.f, 2, "Jax", 0, 0},
        {24453,     width * 0.35f, height * 0.55f - 60.f, 3, "FunnyGame", 0, 0},
        {345756,    width * 0.45f, height * 0.50f - 60.f, 4, "MasK463", 0, 0},
        {86051,     width * 0.55f, height * 0.52f - 60.f, 5, "Lyod", 0, 0},
        {344840,    width * 0.65f, height * 0.60f - 60.f, 6, "FlatterDesert", 0, 0},
        {63775536,  width * 0.72f, height * 0.70f - 60.f, 7, "Alphalaneous", 0, 0},
        {4337980,   width * 0.65f, height * 0.80f - 60.f, 8, "yakine", 0, 0},
        {4172745,   width * 0.57f, height * 0.70f - 40.f, 9, "oISSACo", 0, 0},
        {127828956, width / 2, height / 2, 10, "Pb207", 0, 0},
    };
    // WORLD 2: EASY (2 Sao - 100% map từ Alpha Pack & Beginner Pack)
    if (worldNum == 2) return {
        {6508283,   width * 0.25f, height * 0.75f, 1, "DiMaViKuLov26", 0, 0},
        {58977211,  width * 0.50f, height * 0.75f, 2, "BranSilver", 0, 0},
        {50978,     width * 0.75f, height * 0.75f, 3, "MasK463", 0, 0},
        {52128,     width * 0.25f, height * 0.65f, 4, "Player", 0, 0},
        {84592,     width * 0.50f, height * 0.65f, 5, "Supermoon", 0, 0},
        {11630859,  width * 0.75f, height * 0.65f, 6, "x8Px", 0, 0},
        {11945914,  width * 0.25f, height * 0.55f, 7, "SEM 1", 0, 0},
        {4454123,   width * 0.50f, height * 0.55f, 8, "JerkRat", 0, 0},
        {13935609,  width * 0.75f, height * 0.55f, 9, "lilbin", 0, 0},
        {10970301,  width * 0.43f, height * 0.45f, 10, "Spa8", 0, 0},
        {110044659, width * 0.53f, height * 0.35f, 11, "bli", 0, 0},
    };
    // WORLD 3: NORMAL (3 Sao - 100% map từ Alpha Pack, Beginner Pack & Map Quốc dân)
    if (worldNum == 3) return {
        {11940,      width * 0.12f, height * 0.28f, 1, "Cody", 0, 0},
        {53303,      width * 0.28f, height * 0.18f, 2, "Player", 0, 0},
        {57579,      width * 0.44f, height * 0.18f, 3, "ka2stgo", 0, 0},
        {57901,      width * 0.60f, height * 0.18f, 4, "1029", 0, 0},
        {15803396,   width * 0.76f, height * 0.18f, 5, "Jerry4", 0, 0},
        {31280642,   width * 0.88f, height * 0.28f, 6, "izhar", 0, 0},
        {32338202,   width * 0.50f, height * 0.50f, 7, "GD Jose", 0, 0},
    };
    // WORLD 4: HARD (4-5 Sao - 100% map từ Map Packs & Gauntlets)
    if (worldNum == 4) return {
        {1642022,   width * 0.22f, height * 0.80f, 1, "Creator Cloud", 0, 0},
        {28179535,  width * 0.38f, height * 0.80f, 2, "UserNameDefault", 0, 0},
        {4567195,   width * 0.62f, height * 0.80f, 3, "Metronic", 0, 0},
        {57651,     width * 0.78f, height * 0.80f, 4, "KSB", 0, 0},
        {15801329,  width * 0.22f, height * 0.65f, 5, "StiwardGD12", 0, 0},
        {27732941,  width * 0.38f, height * 0.65f, 6, "Nicki1202", 0, 0},
        {20635816,  width * 0.62f, height * 0.65f, 7, "Berkoo", 0, 0},
        {4585670,   width * 0.78f, height * 0.65f, 8, "Jeyzor", 0, 0},
        {150245,    width * 0.22f, height * 0.50f, 9, "Scanbrux", 0, 0},
        {151245,    width * 0.38f, height * 0.50f, 10, "Mixroid", 0, 0},
        {506009,    width * 0.62f, height * 0.50f, 11, "SpacePark", 0, 0},
        {28193241,  width * 0.78f, height * 0.50f, 12, "f3lixsram", 0, 0},
        {29094196,  width * 0.50f, height * 0.35f, 13, "God Of Music", 0, 0},
        {29424929,  width * 0.50f, height * 0.12f, 14, "TheRealSalad", 0, 0},
    };
    // WORLD 5: HARDER (6-7 Sao - 100% map từ Map Packs & Gauntlets)
    if (worldNum == 5) return {
        {77654,     width * 0.50f, height * 0.20f, 1, "ProLevel2", 0, 0},
        {77879,     width * 0.72f, height * 0.34f, 2, "IIINePtunEIII", 0, 0},
        {4573693,   width * 0.78f, height * 0.56f, 3, "Xstar7", 0, 0},
        {4573866,   width * 0.60f, height * 0.72f, 4, "RoXye", 0, 0},
        {95727598,  width * 0.32f, height * 0.72f, 5, "kmjfire", 0, 0},
        {53884,     width * 0.18f, height * 0.45f, 6, "IAmCody", 0, 0},
        {85065,     width * 0.50f, height * 0.50f, 7, "Cody", 0, 0},
    };
    // WORLD 6: INSANE (8-9 Sao - 100% map từ Insane Pack & Map kinh điển dễ)
    if (worldNum == 6) return {
        {471354,    width * 0.20f, height * 0.60f, 1, "Geometry God", 0, 0},
        {87960,     width * 0.80f, height * 0.55f, 2, "IIINePtunEIII", 0, 0},
        {116806,    width * 0.65f, height * 0.40f, 3, "IIINePtunEIII", 0, 0},
        {278956,    width * 0.30f, height * 0.35f, 4, "IIINePtunEIII", 0, 0},
        {79275,     width * 0.75f, height * 0.30f, 5, "IIINePtunEIII", 0, 0},
        {57436521,  width * 0.50f, height * 0.65f, 6, "jackaezie", 0, 0},
        {31372254,  width * 0.35f, height * 0.50f, 7, "GD Jose", 0, 0},
        {86108,     width * 0.60f, height * 0.25f, 8, "tunar98", 0, 0},
        {150769793, width * 0.25f, height * 0.25f, 9, "Debihan", 0, 0},
    };
    // WORLD 7: EASY DEMON (10 Sao - 100% map từ Demon Pack chính thức)
    if (worldNum == 7) return {
        {13519,     width * 0.88f, height * 0.25f, 1, "Jax", 0, 0},
        {55520,     width * 0.75f, height * 0.35f, 2, "timeless real", 0, 0},
        {57730,     width * 0.66f, height * 0.45f, 3, "Jax", 0, 0},
        {70059,     width * 0.55f, height * 0.55f, 4, "TheRealDarnoc", 0, 0},
        {566659,    width * 0.44f, height * 0.65f, 5, "RealOggY", 0, 0},
        {95484955,  width * 0.33f, height * 0.75f, 6, "Ghotstav", 0, 0},
        {146784815, width * 0.22f, height * 0.85f, 7, "Colon", 0, 0},
        {131961665, width * 0.35f, height * 0.38f, 8, "GenteelNoobie", 0, 0},
    };
    // WORLD 8: MEDIUM DEMON (10 Sao - 100% map kinh điển & Gauntlet)
    if (worldNum == 8) return {
        {1908735,    width * 0.20f, height * 0.86f, 1, "Jax", 0, 0},
        {83444471,   width * 0.50f, height * 0.70f, 2, "100foxes", 0, 0},
        {220369,     width * 0.80f, height * 0.86f, 3, "SpacePark", 0, 0},
        {34085027,   width * 0.86f, height * 0.70f, 4, "motleyorc", 0, 0},
        {18834999,   width * 0.76f, height * 0.50f, 5, "Serponge", 0, 0},
        {130414,     width * 0.76f, height * 0.30f, 6, "darnoc2", 0, 0},
        {4390408,    width * 0.80f, height * 0.14f, 7, "WhitePartyhat", 0, 0},
        {1567615,    width * 0.50f, height * 0.14f, 8, "Dorabae", 0, 0},
        {65044525,   width * 0.20f, height * 0.14f, 9, "Serponge", 0, 0},
        {83941297,   width * 0.14f, height * 0.30f, 10, "Mulpan", 0, 0},
        {511533,     width * 0.24f, height * 0.50f, 11, "TrueNature", 0, 0},
        {34607585,   width * 0.14f, height * 0.70f, 12, "Serponge", 0, 0},
        {104138684,  width * 0.50f, height * 0.50f, 13, "MathisCreator", 0, 0},
    };
    return {};
}

struct World {
    std::string title;
    std::string desc;
    std::string audio;
    std::vector<WorldLevel> levels;
};

inline std::vector<World> getWorlds(float width, float height) {
    return {
        {"W1 - Auto Genesis", "Relax and enjoy the rhythm (Auto 1*)", "TinyGroove.mp3"_spr, getWorldLevels(width, height, 1)},
        {"W2 - Breeze Plains", "Your first jumps (Easy 2*)", "TinyGroove.mp3"_spr, getWorldLevels(width, height, 2)},
        {"W3 - Steady Path", "Building your timing (Normal 3*)", "TinyGroove.mp3"_spr, getWorldLevels(width, height, 3)},
        {"W4 - Rising Hills", "A step up in speed (Hard 4*-5*)", "TinyGroove.mp3"_spr, getWorldLevels(width, height, 4)},
        {"W5 - Fierce Canyon", "Test your reflexes (Harder 6*-7*)", "TinyGroove.mp3"_spr, getWorldLevels(width, height, 5)},
        {"W6 - Storm Fortress", "Fast-paced challenges (Insane 8*-9*)", "TinyGroove.mp3"_spr, getWorldLevels(width, height, 6)},
        {"W7 - Demon Gate", "Your first Demon trials (Easy Demon)", "TinyGroove.mp3"_spr, getWorldLevels(width, height, 7)},
        {"W8 - Abyssal Core", "The final Medium Demon showdown!", "TinyGroove.mp3"_spr, getWorldLevels(width, height, 8)}
    };
}
