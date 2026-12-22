#include <ParsingLib.h>

void setup() {
    Serial.begin(9600);
    Serial.println("=== ParsingLib - Esempio completo ===\n");

    // 1. ParsingData con 3 parametri (delimitatore default: virgola)
    String packed = ParsingLib::ParsingData("temp", "25.5", "umidita");
    Serial.print("Packing: ");
    Serial.println(packed);
    // Output: temp,25.5,umidita

    // 2. ParsingData con delimitatore personalizzato
    String custom = ParsingLib::ParsingData("a", "b", "c", ';');
    Serial.print("Custom delim: ");
    Serial.println(custom);
    // Output: a;b;c

    // 3. ParsingData con array di String
    String dataArray[] = {"sensor1", "123", "OK", "active"};
    String fromArray = ParsingLib::ParsingData(dataArray, 4);
    Serial.print("From array: ");
    Serial.println(fromArray);
    // Output: sensor1,123,OK,active

    // 4. DeParsing: divide la stringa e restituisce i campi
    int count;
    String* fields = ParsingLib::DeParsing("temp,25.5,umidita,60", ',', count);

    if (ParsingLib::isValid(count)) {
        Serial.print("\nCampi trovati: ");
        Serial.println(count);
        for (int i = 0; i < count; i++) {
            Serial.print("  Campo ");
            Serial.print(i);
            Serial.print(": ");
            Serial.println(fields[i]);
        }
        delete[] fields;  // Libera la memoria!
    } else {
        Serial.println("Errore nel parsing!");
    }

    // 5. countFields: conta i campi senza dividere
    int total = ParsingLib::countFields("a,b,c,d,e", ',');
    Serial.print("\nTotale campi: ");
    Serial.println(total);

    // 6. getField: accedi a un singolo campo
    String campo2 = ParsingLib::getField("nome,eta,citta", ',', 1);
    Serial.print("Campo all'indice 1: ");
    Serial.println(campo2);
    // Output: eta

    // 7. Stringa vuota: gestione errori
    String empty = "";
    String* result = ParsingLib::DeParsing(empty, ',', count);
    if (!ParsingLib::isValid(count)) {
        Serial.println("\nStringa vuota rilevata - gestita correttamente");
    }
}

void loop() {}
