#include <iostream>
#include <filesystem>
#include <fstream>
using namespace std;


int main() {

    string filePath = "/Users/khangh/Documents/CSUSM/4th-year-fall/cs542-se/Final_Project/FileViewer/logs/server.log";
    uintmax_t fileSize = filesystem::file_size(filePath);
    std::cout << "File Size: " << fileSize << endl;

    // 739, 982
    uintmax_t lastReadPosition = 739;

    if (fileSize == lastReadPosition) {
        cout << "No updates to the file" << endl;
        return 0;
    }
    else if (fileSize < lastReadPosition) {
        cout << "File got corrupted or deleted" << endl;
        return 0;
    }
        
    // if there is new information in the file 
    string text_str = "";
    string text = "";

    ifstream MyReadFile(filePath);

    // move the read pointer to the lastReadPosition from the start of the file
    MyReadFile.seekg(lastReadPosition, std::ios::beg);

    while (getline (MyReadFile, text)) {
        text_str += text + "\n";
        lastReadPosition += text.size() + 1;
    }

    std::cout << text_str;

    // lastReadPosition = fileSize;
    cout << "Last Read Position: " << lastReadPosition << endl;
    MyReadFile.close();
    return 0;
}


