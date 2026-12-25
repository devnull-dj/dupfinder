#include "scanner.hpp"
#include <iostream>
#include <filesystem>
#include <sys/stat.h>
#include <string>

using namespace std;
namespace fs  = std::filesystem;


void Scanner::Traverse(const string& dirpath){
    size_t cnt = 0;

    // this struct will differentiate a file from folder
    // struct stat sb;

    // loop until all items of folders are read
    for(const auto& entry: fs::recursive_directory_iterator(dirpath)){


        // convert path to const char * in subsequent lines
        // filesystem::path outfilename = entry.path();   //entry.path is returning complete path of the current folder 
        // string outfilename_str = outfilename.string(); // making it string here
        // const char* dirpath = outfilename_str.c_str(); //c_str() returns a pointer to a null-terminated C-style character array representing the contents of the string.


        // // test whther path points to non-folder or not, if yes than display path
        // if(stat(dirpath, &sb) == 0 && !(sb.st_mode & S_IFDIR)){
        //     cout << dirpath << endl;
        // }


        fs::path outfilename (entry.path());



        if(entry.is_regular_file()){
            cout << outfilename.filename() << endl;
            cnt+=1;
        }

        cout << cnt << endl;
    }



}
