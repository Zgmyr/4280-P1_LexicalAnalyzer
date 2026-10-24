/**
 * P1.cpp
 * Zachary Gmyr
 * CMP SCI 4280 - Program Translation Project
 * 10.16.2026
 * 
 * DESCRIPTION: ..
 * 
 */

#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include "scanner.h"

using namespace std;

int main(int argc, char* argv[]) {

    // store program input as a file to be read by the scanner
    ifstream inputFile;
    
	// validate argument count
	if (argc > 2) {
        cout << "ERROR: too many arguments were passed to P1; 0 or 1 arguments are expected" << endl;
        exit(1);
    }
	
	// handle one of 3 valid P1 invocations (keyboard / redirection / file argument)
	if (argc == 1) {
        // read from standard input (keyboard or redirection)
		
        // temporary file to store standard input (keyboard or redirection)
        ofstream tempFile("tmp_input.fs26s2");
        if (!tempFile) {
            cout << "ERROR: failed to open 'tmp_input.fs26s2' file for writing" << endl;
            exit(1);
        }
        
        cout << "Input tokens to be read by the lexical analyzer, then signal EOF when finished:\n"
			"(EOF: Ctrl+Z then ENTER on Windows, or Ctrl+D on Linux)\n";
		
        char ch;

        while (cin.get(ch))
            tempFile.put(ch);
        
        cout << "Standard input saved to \'tmp_input.fs26s2\' temporary file\n";

        // close temporary input file and reopen for reading
        tempFile.close();
        inputFile.open("tmp_input.fs26s2");
        if (!inputFile) {
            cout << "ERROR: failed to open tmp_input.fs26s2 for reading" << endl;
            exit(1);
        }
	}
	else {
		// read from file argument (argv[1])
        string baseFilename = string(argv[1]);

        inputFile.open(baseFilename + ".fs26s2");
        if (!inputFile) {
            cout << "ERROR: failed to open " << baseFilename + ".fs26s2" << " for reading" << endl;
            exit(1);
        }
	}


    
    
    
    
    return 0;
}
