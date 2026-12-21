#ifndef SERIALIZATION_H
#define SERIALIZATION_H

#include <fstream>
#include <string>
#include <cstdint>

using namespace std;

class FileWriter {
private:
    ofstream output;
    bool binary;
    void writeNumber(uint32_t value);

public:
    FileWriter(const string& path, const string& type, bool binaryFormat, int size);
    void write(const string& value);
    void finish();
};

class FileReader {
private:
    ifstream input;
    bool binary;
    int count;
    uint32_t readNumber();

public:
    FileReader(const string& path, const string& type, bool binaryFormat);
    int size() const;
    string read();
    void finish();
};

#endif
