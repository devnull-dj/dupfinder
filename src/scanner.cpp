#include "scanner.hpp"
#include "hasher.hpp"
#include <iostream>
#include <filesystem>
#include <openssl/sha.h>
#include <string>
#include <vector>
#include <unordered_map>
#include <iomanip>



using namespace std;
namespace fs  = std::filesystem;


struct FileInfo{
    fs::path filePath;
    uintmax_t size{};
    string hash;
};

auto truncate = [](const string& s, size_t max) {
    return s.size() <= max ? s : s.substr(0, max - 3) + "...";
};

void Scanner::Traverse(const string& dirpath){

    unordered_map<uintmax_t, vector<FileInfo>> sizeGroups;

    // loop until all items of folders are read
    for(const auto& entry: fs::recursive_directory_iterator(dirpath, 
        fs::directory_options::skip_permission_denied)){

        fs::path outfilename (entry.path());

        if(entry.is_regular_file()){
            // cout << outfilename.filename() << "---" << entry.file_size() << endl;
            sizeGroups[entry.file_size()].push_back({entry.path(), entry.file_size(), {}});
        }

    }

    bool found = false;

        // header
    cout << left << setw(10) << "Size" << " | " << setw(55) << "Files" << "\n\n";

    for (auto& [size, files] : sizeGroups) {
        if (files.size() < 2) continue;

        // group by hash to find true duplicates
        unordered_map<string, vector<fs::path>> byHash;
        for (const auto& f : files)
            byHash[f.hash].push_back(f.filePath);

        for (const auto& [h, dups] : byHash) {
            if (dups.size() < 2) {
                continue;
            };

            // build the file list string
            found = true;
            string fileList;
            for (size_t i = 0; i < dups.size(); ++i) {
                if (i) fileList += ", ";
                fileList += truncate(dups[i].string(), 100);
            }
            cout << string(100, '-') << "\n";
            cout << left << setw(10) << size << " | " << setw(55)
                 << fileList << "  [" << h.substr(0, 12) << "]\n";
        }
    }

    if (!found) {
        cout << "No duplicate files exists.\n";
        return;
    }

    cout << "\nDelete duplicates? (y/n): ";
    char choice;
    cin >> choice;

    if (choice != 'y' && choice != 'Y') {
        cout << "No files deleted.\n";
        return;
    }

    size_t deleted = 0;
    for (auto& [size, files] : sizeGroups) {
        if (files.size() < 2) continue;

        unordered_map<string, vector<fs::path>> byHash;
        for (const auto& f : files)
            byHash[f.hash].push_back(f.filePath);

        for (auto& [h, dups] : byHash) {
            if (dups.size() < 2) continue;

            // keep dups[0] as original, delete the rest
            for (size_t i = 1; i < dups.size(); ++i) {
                if (fs::remove(dups[i])) {
                    cout << "  Deleted: " << dups[i].string() << "\n";
                    deleted++;
                } else {
                    cerr << "  Failed to delete: " << dups[i].string() << "\n";
                }
            }
        }
    }

    cout << "\n" << deleted << " duplicate(s) deleted.\n";   

}
