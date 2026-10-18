#ifndef TOKEN_H
#define TOKEN_H

#include <string>

// token identifiers
enum TokenID {
    // end-of-file and identifiers
    EOFtk,
    IDtk,
    
    // keywords
    GOtk,
    OGtk,
    IFtk,
    FItk,
    LOOPtk,
    POOLtk,
    VARtk,
    INtk,
    OUTtk,
    FUNCtk,
    RETtk,

    // integers
    INTtk,

    // operators
    LEtk,
    LTtk,
    GEtk,
    GTtk,

    EQtk,
    EQEQtk,
    NEQtk,

    CARETtk,
    PERCENTtk,
    ASTERISKtk,
    MINUStk,
    PLUStk,
    
    // delimiters
    COLtk,
    SEMICOLtk,
    
    LPARENtk,
    RPARENtk,
    LBRACEtk,
    RBRACEtk,
    LBRACKETtk,
    RBRACKETtk,

};

// token representation (identification, instance, line #)
struct Token {
    TokenID tokenID;
    std::string tokenInstance;
    int lineNum;
};

#endif