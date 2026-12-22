#include "ParsingLib.h"

char ParsingLib::_delimiter = ',';

ParsingLib::ParsingLib() {}

void ParsingLib::setDelimiter(char delim) {
    _delimiter = delim;
}

String ParsingLib::trim(String str) {
    int start = 0;
    int end = str.length() - 1;
    while (start <= end && (str[start] == ' ' || str[start] == '\t' || str[start] == '\r' || str[start] == '\n')) {
        start++;
    }
    while (end >= start && (str[end] == ' ' || str[end] == '\t' || str[end] == '\r' || str[end] == '\n')) {
        end--;
    }
    return str.substring(start, end + 1);
}

// --- ParsingData: overloads with a fixed number of arguments ---

String ParsingLib::ParsingData(const char* data1) {
    return String(data1);
}

String ParsingLib::ParsingData(const char* data1, const char* data2) {
    String result = String(data1);
    result += ",";
    result += String(data2);
    return result;
}

String ParsingLib::ParsingData(const char* data1, const char* data2, const char* data3) {
    String result = String(data1);
    result += ",";
    result += data2;
    result += ",";
    result += data3;
    return result;
}

String ParsingLib::ParsingData(const char* data1, const char* data2, const char* data3, const char* data4) {
    String result = String(data1);
    result += ",";
    result += data2;
    result += ",";
    result += data3;
    result += ",";
    result += data4;
    return result;
}

String ParsingLib::ParsingData(const char* data1, const char* data2, const char* data3, const char* data4, const char* data5) {
    String result = String(data1);
    result += ",";
    result += data2;
    result += ",";
    result += data3;
    result += ",";
    result += data4;
    result += ",";
    result += data5;
    return result;
}

String ParsingLib::ParsingData(const char* data1, const char* data2, const char* data3, const char* data4, const char* data5, const char* data6) {
    String result = String(data1);
    result += ",";
    result += data2;
    result += ",";
    result += data3;
    result += ",";
    result += data4;
    result += ",";
    result += data5;
    result += ",";
    result += data6;
    return result;
}

String ParsingLib::ParsingData(const char* data1, const char* data2, const char* data3, const char* data4, const char* data5, const char* data6, const char* data7) {
    String result = String(data1);
    result += ",";
    result += data2;
    result += ",";
    result += data3;
    result += ",";
    result += data4;
    result += ",";
    result += data5;
    result += ",";
    result += data6;
    result += ",";
    result += data7;
    return result;
}

String ParsingLib::ParsingData(const char* data1, const char* data2, const char* data3, const char* data4, const char* data5, const char* data6, const char* data7, const char* data8) {
    String result = String(data1);
    result += ",";
    result += data2;
    result += ",";
    result += data3;
    result += ",";
    result += data4;
    result += ",";
    result += data5;
    result += ",";
    result += data6;
    result += ",";
    result += data7;
    result += ",";
    result += data8;
    return result;
}

// --- Overloads with a custom delimiter ---

String ParsingLib::ParsingData(const char* data1, const char* data2, char delimiter) {
    String result = String(data1);
    result += delimiter;
    result += String(data2);
    return result;
}

String ParsingLib::ParsingData(const char* data1, const char* data2, const char* data3, char delimiter) {
    String result = String(data1);
    result += delimiter;
    result += data2;
    result += delimiter;
    result += data3;
    return result;
}

String ParsingLib::ParsingData(const char* data1, const char* data2, const char* data3, const char* data4, char delimiter) {
    String result = String(data1);
    result += delimiter;
    result += data2;
    result += delimiter;
    result += data3;
    result += delimiter;
    result += data4;
    return result;
}

// --- Overload that accepts a String array ---

String ParsingLib::ParsingData(String* dataArray, int count, char delimiter) {
    if (dataArray == nullptr || count <= 0) return "";
    String result = dataArray[0];
    for (int i = 1; i < count; i++) {
        result += delimiter;
        result += dataArray[i];
    }
    return result;
}

// --- DeParsing ---

String* ParsingLib::DeParsing(String input, char delimiter, int& count) {
    if (input.length() == 0) {
        count = PARSING_ERROR;
        return nullptr;
    }

    count = 1;
    for (int i = 0; i < (int)input.length(); i++) {
        if (input[i] == delimiter) count++;
    }

    String* fields = new String[count];
    int fieldIndex = 0;
    int start = 0;

    for (int i = 0; i <= (int)input.length(); i++) {
        if (i == (int)input.length() || input[i] == delimiter) {
            fields[fieldIndex] = trim(input.substring(start, i));
            fieldIndex++;
            start = i + 1;
        }
    }

    return fields;
}

// --- Utilities ---

int ParsingLib::countFields(String input, char delimiter) {
    if (input.length() == 0) return 0;
    int count = 1;
    for (int i = 0; i < (int)input.length(); i++) {
        if (input[i] == delimiter) count++;
    }
    return count;
}

String ParsingLib::getField(String input, char delimiter, int index) {
    if (input.length() == 0 || index < 0) return "";
    int current = 0;
    int start = 0;
    for (int i = 0; i <= (int)input.length(); i++) {
        if (i == (int)input.length() || input[i] == delimiter) {
            if (current == index) return trim(input.substring(start, i));
            current++;
            start = i + 1;
        }
    }
    return "";
}

bool ParsingLib::isValid(int count) {
    return count != PARSING_ERROR && count > 0;
}
