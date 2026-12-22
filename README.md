# ParsingDT-ArduinoLIB
ParsingData

La funzione accetta fino a 8 parametri di tipo const char* e li unisce in un'unica stringa separata dal delimitatore (virgola di default). Esiste anche una versione che accetta un array di String con un contatore, utile quando il numero di dati non è noto a compile-time. Il delimitatore può essere personalizzato passando un ultimo parametro char.
DeParsing

Questa è la funzione chiave. Prende una stringa, la scorre carattere per carattere e ogni volta che trova il delimitatore taglia la stringa in due. Restituisce un array dinamico di String tramite new String[count]. Importante: dopo aver usato il risultato, devi chiamare delete[] fields per liberare la memoria, altrimenti su schede con poca RAM (come Arduino UNO) andrai incontro a frammentazione della memoria.
Gestione errori

Il parametro count viene impostato a PARSING_ERROR (-1) quando la stringa in input è vuota o non valida. La funzione isValid() controlla se il risultato è utilizzabile. Questo evita crash e comportamenti indefiniti.
Trim automatico

Ogni campo estratto viene passato attraverso la funzione trim() che rimuove spazi, tab, ritorni a capo e caratteri di nuova riga. Questo rende la libreria robusta anche con dati sporchi, ad esempio "temp , 25.5 , umidita" viene pulito automaticamente.
Memoria e performance

Su Arduino UNO (2KB RAM) la libreria è leggera perché non usa std::vector o std::string. Usa esclusivamente String di Arduino e allocazione dinamica controllata. Per progetti con molti parsing in loop, considera di预先riservare la memoria o usare un buffer fisso.
