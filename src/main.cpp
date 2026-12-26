#include "scanner.hpp"
#include <iostream>

using namespace std;


int main(int argc, char* argv[]){
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <directory>\n";
        return 1;
    }
    
    string dirpath = argv[1];
    

    // calling traverse
    Scanner sc;
    sc.Traverse(dirpath);

}

