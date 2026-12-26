#include "scanner.hpp"
#include <iostream>
#include <filesystem>
#include <sys/stat.h>
#include <string>
#include <vector>
#include <unordered_map>



using namespace std;
namespace fs  = std::filesystem;


struct FileInfo{
    fs::path filePath;
    uintmax_t size{};

};



void Scanner::Traverse(const string& dirpath){

    // this struct will differentiate a file from folder
    // struct stat sb;

    unordered_map<uintmax_t, vector<FileInfo>> sizeGroups;

    // loop until all items of folders are read
    for(const auto& entry: fs::recursive_directory_iterator(dirpath, 
        fs::directory_options::skip_permission_denied)){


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
            // cout << outfilename.filename() << "---" << entry.file_size() << endl;
            // cnt+=1;
            sizeGroups[entry.file_size()].push_back({entry.path(), entry.file_size()});
        }

    }

    cout << "{\n";
    for (const auto& [sizes, files] : sizeGroups) {
        if(files.size() > 1){
            cout << sizes << " : ";
            cout << "[";
            for(const auto& f : files){
                cout << f.filePath << ",";
            }
            cout << "],";
            cout << "\n";
        }
    }

    cout << "}\n";

}
