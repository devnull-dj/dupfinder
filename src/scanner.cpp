#include "scanner.hpp"
#include <iostream>
#include <filesystem>
#include <sys/stat.h>
#include <string>

using namespace std;
namespace fs  = std::filesystem;


void Scanner::Traverse(const string& dirpath){

    // this struct will differentiate a file from folder
    struct stat sb;

    // loop until all items of folders are read
    for(const auto& entry: fs::directory_iterator(dirpath)){


        // convert path to const char * in subsequent lines
        filesystem::path outfilename = entry.path();
        string outfilename_str = outfilename.string();
        const char* dirpath = outfilename_str.c_str();


        // test whther path points to no folder or not, if yes than display path
        if(stat(dirpath, &sb) == 0 && !(sb.st_mode & S_IFDIR)){
            cout << dirpath << endl;
        }
    }



}
