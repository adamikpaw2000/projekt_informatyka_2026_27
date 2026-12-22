# projekt_informatyka_2026_27
Autor: Adam pawłowski ARiSS 
Laboratorium informatyki 2026/27
Temat projektu: Gra statki kosmiczne (Space Invaders, SFML 3, C++)

Zakres indywidualny:
- Sceneria gry: gra w oknie 2D z paletką/statkiem gracza na dole ekranu, falą przeciwników u góry oraz pociskami gracza 
- Liczba graczy: 1 gracz (sterowanie paletką i strzelanie)
- Liczba przeciwników: fala przeciwników generowana siatką w Game::spawnEnemies() (liczba i HP wrogów są zarządzane w Game oraz zapisywane w GameState)
- Liczba poziomów: 3
- Aktywności dostarczające punktów: trafianie i niszczenie przeciwników (+100 pkt za zniszczenie wroga; wynik zapisywany w last_score.txt)
- Aktywności pozbawiające punktów: brak osobnego odliczania punktów (przeciwnicy nie strzelają); utrata postępu następuje przy zejściu przeciwników do linii gracza lub resecie rundy

Sterowanie i zapis stanu (Etap 3):
- Strzałki / A, D: ruch paletki
- F5 / S: zapis stanu gry do savegame.txt
- F9 / L: wczytanie stanu gry z savegame.txt
- ESC: powrót do menu i zapis ostatniego wyniku do last_score.txt

Zmiany między posczególnymi etapami
- Etap 1: podstawowe klasy (Enemy, Bullet, Paletka), startowa logika gry i .gitignore
- Etap 2: rozbudowa o Menu, maszynę stanów oraz integrację komponentów gry
- Etap 3 (aktualizacja w Etap2/): serializacja i odczyt stanu gry (GameState.h, GameState.cpp -> savegame.txt), trwały zapis ostatniego wyniku (last_score.txt), ekran Wyniki w main.cpp, pasek podpowiedzi HUD, ruch paletki zależny od dt (Paletka.h, Game.cpp) i porządki w Game.h
- Etap4 (aktualizacja w Etap3/): 3 poziomy, skalowanie trudnosci i ekran wygranej


