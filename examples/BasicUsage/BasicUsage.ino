#include <ParsingLib.h>

void setup() {
    Serial.begin(9600);
    Serial.println("=== ParsingLib - Complete Example ===\n");

    // 1. ParsingData with 3 values (default delimiter: comma)
    String packed = ParsingLib::ParsingData("temp", "25.5", "humidity");
    Serial.print("Packing: ");
    Serial.println(packed);
    // Output: temp,25.5,humidity

    // 2. ParsingData with a custom delimiter
    String custom = ParsingLib::ParsingData("a", "b", "c", ';');
    Serial.print("Custom delim: ");
    Serial.println(custom);
    // Output: a;b;c

    // 3. ParsingData with a String array
    String dataArray[] = {"sensor1", "123", "OK", "active"};
    String fromArray = ParsingLib::ParsingData(dataArray, 4);
    Serial.print("From array: ");
    Serial.println(fromArray);
    // Output: sensor1,123,OK,active

    // 4. DeParsing: splits a string and returns its fields
    int count;
    String* fields = ParsingLib::DeParsing("temp,25.5,humidity,60", ',', count);

    if (ParsingLib::isValid(count)) {
        Serial.print("\nFields found: ");
        Serial.println(count);
        for (int i = 0; i < count; i++) {
            Serial.print("  Field ");
            Serial.print(i);
            Serial.print(": ");
            Serial.println(fields[i]);
        }
        delete[] fields;  // Free the allocated memory.
    } else {
        Serial.println("Parsing error!");
    }

    // 5. countFields: counts fields without splitting the string
    int total = ParsingLib::countFields("a,b,c,d,e", ',');
    Serial.print("\nTotal fields: ");
    Serial.println(total);

    // 6. getField: access a single field
    String field2 = ParsingLib::getField("name,age,city", ',', 1);
    Serial.print("Field at index 1: ");
    Serial.println(field2);
    // Output: age

    // 7. Empty string: error handling
    String empty = "";
    String* result = ParsingLib::DeParsing(empty, ',', count);
    if (!ParsingLib::isValid(count)) {
        Serial.println("\nEmpty string detected and handled correctly");
    }
}

void loop() {}
