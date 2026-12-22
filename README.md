# ParsingDT-ArduinoLIB

An Arduino library for joining and splitting strings using a customizable delimiter.

## Installation

Open `ParsingDT-ArduinoLIB` as a library in the Arduino IDE, or copy the repository folder into the IDE's `libraries` folder. Include the library in your sketch:

```cpp
#include <ParsingLib.h>
```

A complete example is available at `examples/BasicUsage/BasicUsage.ino`.

## ParsingData

Join 1 to 8 `const char*` values using the default delimiter, `,`:

```cpp
String data = ParsingLib::ParsingData("temp", "25.5", "humidity");
// temp,25.5,humidity
```

For 2, 3, or 4 values, you can pass a delimiter as the final `char` parameter:

```cpp
String data = ParsingLib::ParsingData("a", "b", "c", ';');
// a;b;c
```

When the number of values is only known at runtime, use a `String` array and its element count:

```cpp
String values[] = {"sensor1", "123", "OK"};
String data = ParsingLib::ParsingData(values, 3); // Uses ','
String custom = ParsingLib::ParsingData(values, 3, ';');
```

## DeParsing

`DeParsing()` returns a dynamically allocated array of `String` values and writes the number of fields to the `count` parameter:

```cpp
int count = 0;
String* fields = ParsingLib::DeParsing("temp,25.5,humidity", ',', count);

if (ParsingLib::isValid(count)) {
    for (int i = 0; i < count; i++) {
        Serial.println(fields[i]);
    }
    delete[] fields;
}
```

An empty input sets `count` to `PARSING_ERROR` (`-1`) and returns `nullptr`. Always check `isValid(count)` before accessing the array, and call `delete[] fields` when finished to avoid memory leaks, especially on boards with limited RAM.

Other useful methods:

- `countFields(input, delimiter)` counts fields without allocating an array.
- `getField(input, delimiter, index)` returns the field at the given index, or `""` if the index is out of range.
- `isValid(count)` indicates whether the result from `DeParsing()` is usable.

Fields returned by `DeParsing()` and `getField()` are trimmed of leading and trailing spaces, tabs, CR, and LF. For example, `" temp , 25.5 "` is split into `"temp"` and `"25.5"`.

## License

This project is distributed under the MIT License. See the [LICENSE](LICENSE) file for the full text.
