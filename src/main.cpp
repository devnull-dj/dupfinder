#include "scanner.hpp"
#include <iostream>

using namespace std;


int main(void){

    Scanner *sc = new Scanner();

    string input;
    cout << "Enter directory path: ";
    getline(cin, input);

    // calling traverse
    sc->Traverse(input);

    delete sc;

}

