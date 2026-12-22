#ifndef PARSINGLIB_H
#define PARSINGLIB_H

#include <Arduino.h>

#define PARSING_MAX_FIELDS 32
#define PARSING_ERROR -1

class ParsingLib {
public:
    ParsingLib();

    // Imposta il delimitatore di default
    void setDelimiter(char delim);

    // ParsingData: assembla N dati in una stringa con delimitatore
    static String ParsingData(const char* data1);
    static String ParsingData(const char* data1, const char* data2);
    static String ParsingData(const char* data1, const char* data2, const char* data3);
    static String ParsingData(const char* data1, const char* data2, const char* data3, const char* data4);
    static String ParsingData(const char* data1, const char* data2, const char* data3, const char* data4, const char* data5);
    static String ParsingData(const char* data1, const char* data2, const char* data3, const char* data4, const char* data5, const char* data6);
    static String ParsingData(const char* data1, const char* data2, const char* data3, const char* data4, const char* data5, const char* data6, const char* data7);
    static String ParsingData(const char* data1, const char* data2, const char* data3, const char* data4, const char* data5, const char* data6, const char* data7, const char* data8);

    // Versione con delimitatore personalizzato
    static String ParsingData(const char* data1, const char* data2, char delimiter);
    static String ParsingData(const char* data1, const char* data2, const char* data3, char delimiter);
    static String ParsingData(const char* data1, const char* data2, const char* data3, const char* data4, char delimiter);

    // Versione con array di String
    static String ParsingData(String* dataArray, int count, char delimiter = ',');

    // DeParsing: divide una stringa e restituisce un array di campi
    static String* DeParsing(String input, char delimiter, int& count);

    // Utility
    static int countFields(String input, char delimiter);
    static String getField(String input, char delimiter, int index);
    static bool isValid(int count);

private:
    static char _delimiter;
    static String trim(String str);
};

#endif
