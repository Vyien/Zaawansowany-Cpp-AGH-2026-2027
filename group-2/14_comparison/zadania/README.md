# Porównywanie w C++20 – zadania

Pięć zadań o rosnącej trudności, ćwiczących nowy materiał "Porównywanie" w C++20. Zadania zawierają: `operator<=>`, kategorie porządku z `<compare>`, `= default`, porównania z innym typem oraz bezpieczne `std::cmp_*` i `std::in_range` z `<utility>`.

Treść zadań (z fabułą włącznie), zasady i oczekiwane wyniki znajdują się w pliku [`zadania.md`](zadania.md).

| Folder      | Poziom         | Temat                                          |
| ----------- | -------------- | ---------------------------------------------- |
| `zadanie_1` | Najprostsze #1 | Kontrola paszportowa                           |
| `zadanie_2` | Najprostsze #2 | Spotkanie na dworcu w Czeladzi                 |
| `zadanie_3` | Konkretne      | Ranking plaż Zagłębia                          |
| `zadanie_4` | Trudne         | Ucieczka z Zagłębia: jak dojechać do Katowic   |
| `zadanie_5` | Praktyczne     | Rozkład jazdy z dworca autobusowego w Czeladzi |

---

## Szybki start

Potrzebujesz:

- CMake (≥ 3.12),
- kompilatora z obsługą C++20 (g++ ≥ 10, clang ≥ 13 albo Visual Studio 2019 16.10+ / 2022).

Jeśli czegoś brakuje, zobacz sekcję _"Instalacja narzędzi"_ niżej.

Wszystkie polecenia wpisujesz w terminalu, **w głównym folderze repozytorium** (tam, gdzie leży ten plik).

### Linux i macOS

```bash
cmake -S . -B build
cmake --build build
./build/bin/zadanie_1
```

### Windows (PowerShell lub cmd)

Najpewniej uruchom **„Developer PowerShell for VS 2022"** (jest w menu Start po instalacji Visual Studio), a potem:

```powershell
cmake -S . -B build
cmake --build build
.\build\bin\zadanie_1.exe
```

Zamiast `zadanie_1` wpisz numer zadania, które robisz (`zadanie_2` … `zadanie_5`). Program zawsze trafia do `build/bin/` (na Windowsie `build\bin\`), niezależnie od systemu i kompilatora.

### Po zmianie kodu

Wystarczy ponownie:

```bash
cmake --build build
```

i uruchomić program. Konfigurować (`cmake -S . -B build`) drugi raz nie trzeba.

### Skrót: zbuduj i uruchom jednym poleceniem

```bash
cmake --build build --target uruchom_zadanie_1
```

### Tylko jedno zadanie

Każdy folder zadania ma własny `CMakeLists.txt` i buduje się samodzielnie:

```bash
cd zadanie_1
cmake -S . -B build
cmake --build build
./build/bin/zadanie_1          # Windows: .\build\bin\zadanie_1.exe
```

---

## Jak pracować

1. Otwórz `main.cpp` wybranego zadania i przeczytaj jego treść w [`zadania.md`](zadania.md).
2. Szkielet kompiluje się od razu i wypisuje sporo `[BLAD]`. Tak ma być.
3. Uzupełniaj miejsca oznaczone `// TODO:` i usuwaj linie `static_cast<void>(...); // usuń tę linię po implementacji`.
4. Zbuduj i uruchom. Cel: `Wynik: N/N`.
5. Nie zmieniaj sekcji `Testy - NIE MODYFIKUJ`.

---

## Instalacja narzędzi

**Ubuntu / Debian:**

```bash
sudo apt update
sudo apt install build-essential cmake
```

**macOS** (najpierw `xcode-select --install`, potem [Homebrew](https://brew.sh)):

```bash
brew install cmake
```

**Windows:** zainstaluj [Visual Studio Community 2022](https://visualstudio.microsoft.com/) z komponentem **„Programowanie aplikacji klasycznych w języku C++"** (zawiera kompilator i CMake). Albo osobno CMake: `winget install Kitware.CMake`.

Sprawdź wersje:

```bash
cmake --version
g++ --version        # albo: clang++ --version
```

---

## Gdy coś nie działa

| Objaw                                                             | Co zrobić                                                                                                                                                                   |
| ----------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `cmake: command not found`                                        | Zainstaluj CMake (sekcja wyżej) i otwórz terminal na nowo.                                                                                                                  |
| `Twoj g++ ... jest za stary`                                      | Zainstaluj nowszy kompilator, np. `sudo apt install g++-12`, a potem `cmake -S . -B build -DCMAKE_CXX_COMPILER=g++-12`.                                                     |
| Błąd o niewłaściwym generatorze lub brak kompilatora na Windowsie | Użyj „Developer PowerShell for VS 2022". Albo z MinGW: `cmake -S . -B build -G "MinGW Makefiles"`.                                                                          |
| Dziwne błędy po zmianie kompilatora                               | Usuń folder `build` (`rm -rf build`, na Windowsie `rmdir /s /q build`) i skonfiguruj od nowa.                                                                               |
| `./build/bin/zadanie_1: No such file or directory`                | Sprawdź, czy `cmake --build build` zakończyło się bez błędów. Czy jesteś w głównym folderze repo? Przy budowaniu pojedynczego zadania ścieżka to `zadanie_N/build/bin/...`. |
| Błąd kompilacji w Twoim kodzie                                    | Czytaj od **pierwszego** komunikatu `error`. Kolejne są zwykle jego skutkiem.                                                                                               |

### Awaryjnie: bez CMake

Z głównego folderu repozytorium:

```bash
g++ -std=c++20 -Wall -Wextra zadanie_1/main.cpp -o z1 && ./z1
clang++ -std=c++20 -Wall -Wextra zadanie_1/main.cpp -o z1 && ./z1
```

Visual Studio (Developer Command Prompt):

```bat
cl /std:c++20 /W4 /EHsc /utf-8 zadanie_1\main.cpp /Fe:z1.exe && z1.exe
```
