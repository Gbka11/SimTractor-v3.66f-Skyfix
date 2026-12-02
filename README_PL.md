# skyfix.asi - niebo podaza za kamera (SimTractor 3.5, V3.66f)

*English: [README.md](README.md)*

W oryginalnej grze skybox spoznia sie za kamera o jedna klatke, co widac przy szybkim ruchu kamery (np. wolna kamera). `skyfix.asi` co klatke, tuz przed renderowaniem, ustawia obiekt nieba dokladnie w pozycji kamery.

## Wymagania
* SimTractor 3.5 w wersji **V3.66f** (32-bit).
* Loader ASI do SimTractor V3.66f (osobne pobranie: https://github.com/Gbka11/ASI-loader-for-SimTractor-V3.66f).

## Instalacja
Wrzuc `skyfix.asi` (i opcjonalnie `skyfix.ini`) do folderu `mods` obok `SimTractor.exe`. Bez skrotow klawiszowych. Odinstalowanie: usun pliki.

Dziala z `freecam.asi` i bez niego (podaza za aktywna kamera).

## Ustawienia (`skyfix.ini`)
* `Enabled` - 1 wlaczony, 0 wylaczony.
* `ObjectName` - poczatek nazwy obiektu nieba (domyslnie `SkyAround`).
* `LogSamples` - liczba probek roznicy pozycji nieba i kamery zapisywanych do `skyfix.log` (0 = brak; do diagnostyki).

## Kompilacja ze zrodel
W *x86 Native Tools Command Prompt for VS*: `build.bat` albo

    cl /nologo /LD /O2 /MT /EHa skyfix.cpp /Fe:skyfix.asi user32.lib

## Historia zmian
* **1.0.1** - pierwsze wydanie publiczne: kod i dokumentacja po angielsku, domyslnie cichy log.

## Autor / wsparcie
Sponge (Gbka). Licencja MIT. Napiwki mile widziane, ale nigdy wymagane: https://ko-fi.com/gbka1
