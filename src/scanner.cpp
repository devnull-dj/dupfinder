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

auto truncate = [](const string& s, size_t max) {
    return s.size() <= max ? s : s.substr(0, max - 3) + "...";
};

void Scanner::Traverse(const string& dirpath){

    // this struct will differentiate a file from folder
    // struct stat sb;

    unordered_map<uintmax_t, vector<FileInfo>> sizeGroups;

    // loop until all items of folders are read
    for(const auto& entry: fs::recursive_directory_iterator(dirpath, 
        fs::directory_options::skip_permission_denied)){

        fs::path outfilename (entry.path());

        if(entry.is_regular_file()){
            // cout << outfilename.filename() << "---" << entry.file_size() << endl;
            // cnt+=1;
            sizeGroups[entry.file_size()].push_back({entry.path(), entry.file_size()});
        }

    }

    // cout << "{\n";
    // for (const auto& [sizes, files] : sizeGroups) {
    //     if(files.size() > 1){
    //         cout << sizes << " : ";
    //         cout << "[";
    //         for(const auto& f : files){
    //             cout << f.filePath << ",";
    //         }
    //         cout << "],";
    //         cout << "\n";
    //     }
    // }

    // cout << "}\n";

    #include <iomanip>

    // header
    cout << left << setw(10) << "Size" << " | " << setw(55) << "Files" << "\n";
    // cout << string(70, '=') << "\n";

    for (const auto& [size, files] : sizeGroups) {
        if (files.size() < 2) continue;

        // build the "file1, file2, file3" string
        string fileList;
        for (size_t i = 0; i < files.size(); ++i) {
            if (i) fileList += ", ";
            fileList += truncate(files[i].filePath.string(), 100);
        }
        cout << string(100, '-') << "\n";

         cout << left << setw(10) << size << " | " << setw(55) << fileList << "\n";
    }   

}
