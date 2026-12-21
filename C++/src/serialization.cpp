#include "serialization.h"
#include <iomanip>
#include <limits>
#include <stdexcept>

FileWriter::FileWriter(const string& path, const string& type, bool binaryFormat, int size)
    : output(path, ios::binary), binary(binaryFormat) {
    if (!output) {
        throw runtime_error("Не удалось открыть файл для записи");
    }
    write(type);
    writeNumber(size);
}

void FileWriter::writeNumber(uint32_t value) {
    if (binary) {
        for (int i = 0; i < 4; i++) {
            output.put(static_cast<char>(value & 255));
            value >>= 8;
        }
    } else {
        output << value << '\n';
    }
}

void FileWriter::write(const string& value) {
    if (binary) {
        if (value.size() > numeric_limits<uint32_t>::max()) {
            throw runtime_error("Слишком длинная строка");
        }
        writeNumber(value.size());
        output.write(value.data(), value.size());
    } else {
        output << quoted(value) << '\n';
    }
}

void FileWriter::finish() {
    output.close();
    if (!output) {
        throw runtime_error("Ошибка записи файла");
    }
}

FileReader::FileReader(const string& path, const string& type, bool binaryFormat)
    : input(path, ios::binary), binary(binaryFormat), count(0) {
    if (!input || read() !=type) {
        throw runtime_error("Некорректный файл структуры");
    }
    uint32_t elementCount = readNumber();
    if (elementCount > static_cast<uint32_t>(numeric_limits<int>::max())) {
        throw runtime_error("Некорректное число элементов");
    }
    count = static_cast<int>(elementCount);
}

uint32_t FileReader::readNumber() {
    uint32_t value = 0;
    if (binary) {
        for (int i = 0; i < 4; i++) {
            int byte = input.get();
            if (byte == char_traits<char>::eof()) {
                throw runtime_error("Файл оборван");
            }
            value |= static_cast<uint32_t>(byte) << (8 * i);
        }
    } else {
        input >> ws;
        if (input.peek() < '0' || input.peek() > '9' || !(input >> value)) {
            throw runtime_error("Ошибка чтения числа");
        }
    }
    return value;
}

int FileReader::size() const {
    return count;
}

string FileReader::read() {
    string value;
    if (binary) {
        uint32_t length = readNumber();
        char buffer[4096];
        while (length > 0) {
            uint32_t portion = min(length, static_cast<uint32_t>(sizeof(buffer)));
            if (!input.read(buffer, portion)) {
                throw runtime_error("Файл оборван");
            }
            value.append(buffer, portion);
            length -= portion;
        }
    } else {
        input >> ws;
        if (input.peek() != '"' || !(input >> quoted(value))) {
            throw runtime_error("Ошибка чтения строки");
        }
    }
    return value;
}

void FileReader::finish() {
    if (!binary) {
        input >> ws;
    }
    if (input.peek() != char_traits<char>::eof() || input.bad()) {
        throw runtime_error("Некорректное окончание файла");
    }
}
