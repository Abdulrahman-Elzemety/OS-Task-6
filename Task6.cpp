#include <iostream>
#include <dirent.h>
#include <sys/stat.h>
#include <fstream>
using namespace std;

// Define max number of bins and initialize array
const int MAX_BINS = 1000;
int bins[MAX_BINS] = {0};
int binSize;

// Recursive function to scan directories and pointer to store them
void scan(string path) {
    DIR* dir = opendir(path.c_str());
    if (dir == NULL) return;
    struct dirent* entry;

    // Loop through all entries in the directory
    while ((entry = readdir(dir)) != NULL) {
        string name = entry->d_name;

        if (name == "." || name == "..") continue;
        string fullPath = path + "/" + name;

        // Get file information, if the entry is a regular file get its size and see which bin it belongs to
        struct stat info;
        stat(fullPath.c_str(), &info);

        if (S_ISDIR(info.st_mode)) {
            scan(fullPath); 
        } 
        else if (S_ISREG(info.st_mode)) {
            long long size = info.st_size;
            int bin = size / binSize;

            if (bin < MAX_BINS) {
                bins[bin]++;
            }
        }
    }

    closedir(dir);
}

int main() {
    string path = ".";   
    binSize = 1024;      

    scan(path);

    ofstream outFile("histogram.csv");
    outFile << "Bin,Count\n";

    cout << "Histogram:\n";

    // Loop through bins and print ones with 1+
    for (int i = 0; i < MAX_BINS; i++) {
        if (bins[i] > 0) {
            int start = i * binSize;
            int end = start + binSize - 1;

            cout << start << " - " << end << " : " << bins[i] << endl;
            outFile << start << "-" << end << "," << bins[i] << "\n";
        }
    }
    outFile.close();
    
    return 0;
}