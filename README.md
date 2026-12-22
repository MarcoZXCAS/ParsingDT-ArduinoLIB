# ParsingDT-ArduinoLIB

Libreria Arduino per assemblare e dividere stringhe usando un delimitatore personalizzabile.

## Installazione

Apri `ParsingDT-ArduinoLIB` come libreria in Arduino IDE oppure copia la cartella del repository nella cartella `libraries` dell'IDE. Poi includi la libreria nello sketch:

```cpp
#include <ParsingLib.h>
```

Un esempio completo è disponibile in `examples/BasicUsage/BasicUsage.ino`.

## ParsingData

Unisci da 1 fino a 8 valori `const char*` con il delimitatore predefinito `,`:

```cpp
String data = ParsingLib::ParsingData("temp", "25.5", "umidita");
// temp,25.5,umidita
```

Per 2, 3 o 4 valori puoi passare il delimitatore come ultimo parametro `char`:

```cpp
String data = ParsingLib::ParsingData("a", "b", "c", ';');
// a;b;c
```

Quando il numero di dati è noto solo a runtime, usa un array di `String` e il relativo contatore:

```cpp
String valori[] = {"sensor1", "123", "OK"};
String data = ParsingLib::ParsingData(valori, 3); // usa ','
String custom = ParsingLib::ParsingData(valori, 3, ';');
```

## DeParsing

`DeParsing()` restituisce un array dinamico di `String` e il numero di campi tramite il parametro `count`:

```cpp
int count = 0;
String* campi = ParsingLib::DeParsing("temp,25.5,umidita", ',', count);

if (ParsingLib::isValid(count)) {
    for (int i = 0; i < count; i++) {
        Serial.println(campi[i]);
    }
    delete[] campi;
}
```

La stringa vuota produce `count == PARSING_ERROR` (`-1`) e `campi == nullptr`. Usa sempre `isValid(count)` prima di leggere l'array e chiama `delete[] campi` dopo l'uso per evitare leak di memoria su schede con poca RAM.

Gli altri campi utili sono:

- `countFields(input, delimiter)` conta i campi senza allocare un array.
- `getField(input, delimiter, index)` restituisce un campo diretto; restituisce `""` se l'indice non esiste.
- `isValid(count)` indica se il valore restituito da `DeParsing()` è utilizzabile.

Ogni campo estratto da `DeParsing()` e `getField()` viene trimmato rimuovendo spazi, tab, CR e LF iniziali/finali. Ad esempio, `" temp , 25.5 "` viene diviso in `"temp"` e `"25.5"`.

## Licenza

Questo progetto è distribuito con licenza MIT. Consulta il file [LICENSE](LICENSE) per il testo completo.
