#include <iostream>
#include <filesystem>
using namespace std;


int main() {

    string filePath = "/Users/khangh/Documents/CSUSM/4th-year-fall/cs542-se/Final_Project/FileViewer/logs/server.log";

    cout << filesystem::file_size(filePath);

    return 0;
}


