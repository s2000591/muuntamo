# Muuntamo 0.1

Soitettava sähköasema, 16 ääntä ja yhteinen hitaasti elävä kuorma.
Sointiytimen osasävelpainot, kaksinkertainen magnetostriktiokomponentti ja
kyllästyskäyrä ovat peräisin saman tekijän kirjasto/include/syntikat/Voimala.h:sta.
Uusi malli erottaa raudan ja johtimet stereokuvassa. Niiden hieman eri vireet saavat
pitkän soinnun aaltoilemaan. Kuorma ohjaa kaikkia sydämiä samaan aikaan.

- Core säätää muuntajien hurinaa.
- Load muuttaa kyllästystä ja toisen osasävelen voimakkuutta.
- Lines tuo mukaan tuulessa laulavan rinnakkaisäänen.
- Corona lisää vaiheeseen sidottua surinaa ja lyhyitä purkauksia.
- Bloom pidentää nousua ja jälkisointia. Pitch bend on ±2 puolisävelaskelta.

Pelkkä rauta kuuntelukokeessa vastaa arvoja 0.76 0.29 0 0 0.79.
## Kääntäminen

CMake 3.22+, C++20 ja verkkoyhteys JUCE 8.0.6:n hakemiseen.
Windowsissa Visual Studio 2022 ja Desktop development with C++.

    cmake -S . -B build
    cmake --build build --config Release

VST3 ja Standalone löytyvät build/Muuntamo_artefacts/Release-kansiosta.
Ensiversiossa on JUCE-vakioeditori. Standalone tarvitsee MIDI-syötteen.

## Kuuntelutesti

Riippumaton renderöijä soittaa yhtä sointua 38 sekuntia ja jättää 7 sekuntia hännälle.
Valinnaiset viisi arvoa välillä 0–1 ovat säätimien järjestyksessä.
Esimerkki Bashissa tai Windowsin cmd:ssä valmiilla render-ohjelmalla.

    g++ -O3 -std=c++20 render.cpp -o render
    ./render | ffmpeg -f f32le -ar 48000 -ac 2 -i - -b:a 320k demo.mp3
