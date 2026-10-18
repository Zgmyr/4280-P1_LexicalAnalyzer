#include "scanner.h"

using namespace std;

const pair<string, TokenID> KEYWORDS[] = {
    {"go", GOtk},
    {"og", OGtk},
    {"if", IFtk},
    {"fi", FItk},
    {"loop", LOOPtk},
    {"pool", POOLtk},
    {"var", VARtk},
    {"in", INtk},
    {"out", OUTtk},
    {"func", FUNCtk},
    {"ret", RETtk}
};

