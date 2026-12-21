# Porównywanie w C++20 (`<=>`, `<compare>`, `<utility>`) – zadania laboratoryjne - "Sosnowiec Canon Events"

**Standard:** C++20  
**CMake:** ≥ 3.12

![flaga zagłębia dąbrowskiego](img/01.png)

Jako że jestem z Sosnowca i poczuwam się do lokalnego patriotyzmu, wszystkie zadania dzieją się w Zagłębiu Dąbrowskim, a ich fabuła przybliża trochę ten region. Wszelkie informacje geoadministracyjne w poleceniach są jak najbardziej prawdziwe (source: trust me bro).

| Folder      | Poziom         | Temat                                                        |
| ----------- | -------------- | ------------------------------------------------------------ |
| `zadanie_1` | Najprostsze #1 | Kontrola paszportowa                                         |
| `zadanie_2` | Najprostsze #2 | Spotkanie na dworcu w Czeladzi (`==`, `std::cmp_*`)          |
| `zadanie_3` | Konkretne      | Ranking plaż Zagłębia (`weak_ordering`)                      |
| `zadanie_4` | Trudne         | Ucieczka z Zagłębia (`partial_ordering`, porównania z `int`) |
| `zadanie_5` | Praktyczne     | Rozkład jazdy z Czeladzi (stara klasa bez `<=>`)             |

## Jak pracować

Każdy folder zawiera `CMakeLists.txt` i `main.cpp`. Szkielet kompiluje się od razu i na starcie wypisuje sporo `[BLAD]`. Uzupełniasz miejsca oznaczone `// TODO:` i usuwasz linie `static_cast<void>(...); // usuń tę linię po implementacji`. Kodu w sekcji `Testy - NIE MODYFIKUJ` nie zmieniaj. Zadanie jest zrobione, gdy program wypisuje `Wynik: N/N`.

```bash
cd zadanie_1
cmake -S . -B build
cmake --build build
./build/bin/zadanie_1          # Windows: .\build\bin\zadanie_1.exe
```

Pełna instrukcja dla Linuksa, macOS-a i Windowsa jest w [`README.md`](README.md).

Funkcje pomocnicze w sekcji testów (`rowne`, `mniejsze`, `uporzadkowanie` i inne) zwracają `false`, gdy dany operator jeszcze nie istnieje. Dzięki temu szkielet kompiluje się przed wprowadzeniem rozwiązania.

---

## Zadanie 1 – Kontrola paszportowa

**Poziom:** Najprostsze #1

![kontrola paszportowa](img/02.png)

Granica Zagłębia ze Śląskiem jest szczelna, a przejście między Sosnowcem i Katowicami to już w ogóle strefa zdemilitaryzowana – nikt się nie przeciśnie, a co dopiero człowiek bez wizy. Ostatnio jednak strażnik Hanys sprawdzał daty ważności paszportów „na łoko” i wpuścił innego Hanysa z dokumentem ważnym do 1 grudnia, bo "14 marca jest późnij, wiadomo, 14 > 1”. Pomóż straży granicznej i napraw system bezpieczeństwa, zanim nam się tu pół Katowic zjedzie – niech wreszcie porównuje daty chronologicznie.

Uzupełnij w `main.cpp`:

- **(a)** `Data`: ustaw pola w takiej kolejności, żeby porównywanie było chronologiczne, i dopisz **jeden** `operator<=>` z `= default` (typ zwracany `auto`). Domyślny `<=>` porównuje pola po kolei, od pierwszego zadeklarowanego, więc kolejność pól ma znaczenie. Testy ustawiają pola po nazwach, więc nie zdradzą Ci właściwej kolejności.
- **(b)** `static_assert`: `Data <=> Data` zwraca `std::strong_ordering` (wskazówka: `decltype(Data{} <=> Data{})`).
- **(c)** `czy_wazny`: paszport jest ważny, gdy data ważności nie jest wcześniejsza niż dzisiejsza (ostatni dzień ważności jeszcze się liczy). Użyj tylko operatorów porównania.
- **(d)** `najwczesniej_wygasa`: zwróć najwcześniejszą datę z wektora jednym algorytmem `std::ranges`. Dla pustego wektora zwróć `Data{}`.

**Oczekiwane wyjście:**

```text
[OK]   14.03.2027 == 14.03.2027
[OK]   14.03.2027 != 01.12.2027
[OK]   14.03.2027 < 01.12.2027 (miesiac wazniejszy niz dzien)
[OK]   01.01.2028 > 01.12.2027 (rok wazniejszy niz miesiac)
[OK]   14.03.2027 <= 14.03.2027
[OK]   01.01.2028 >= 14.03.2027
[OK]   wazny do 01.06, dzis 31.05 -> wpuszczony
[OK]   ostatni dzien waznosci -> jeszcze wpuszczony
[OK]   dzien po terminie -> zawrocony
Najwczesniej wygasa: 14.3.2027
[OK]   najwczesniej wygasa 14.03.2027
[OK]   pusty wektor -> Data{}
Wynik: 11/11
```

---

## Zadanie 2 – Spotkanie na dworcu w Czeladzi

**Poziom:** Najprostsze #2

![czeladz dworzec](img/03.png)

Z czego ma się śmiać miasto, z którego śmieje się cała Polska? Co pozostało Sosnowcowi do śmiechu? Właśnie z tego powodu powstała Czeladź. I dokładnie z tego samego powodu od kilkudziesięciu lat nie powstaje tam obiecany dworzec PKP.

Tekst _"spotkajmy się na dworcu w Czeladzi"_ to miód na uszy i gorzkie pocieszenie dla każdego sosnowiczanina zmęczonego niekończącymi się memami o Sosnowcu. Problem zaczyna się wtedy, gdy ktoś weźmie ten żart na serio: jeden kolega idzie na nieistniejący dworzec PKP, drugi rozsądnie na dworzec autobusowy, trzeci spóźnia się o godzinę, a jeszcze inny próbuje się wykręcić i twierdzi, że peronów jest -1.

W tym zadaniu spróbuj ogarnąć logistykę takiego spotkania.

#### Część A: czy w ogóle się spotkacie (`operator==`)?:

Spotkanie dochodzi do skutku tylko wtedy, gdy obie osoby wpisały to samo miasto, miejsce i godzinę. Pytanie, czy _"Czeladź, dworzec PKP, 16:00"_ jest "mniejsze" niż _"Czeladź, dworzec autobusowy, 16:00"_, nie ma żadnego sensu (poza egzystencjalnym). Potrzebujesz więc wyłącznie równości (`==` i `!=`), bez porządkowania (`<`, `>`, `<=`, `>=`).

#### Część B: kiedy kolega kłamie w żywe oczy (pułapka `signed` vs `unsigned`):

W C++ wyrażenie `-1 < v.size()` potrafi zwrócić `false`, bo `-1` zostaje zamienione na ogromną liczbę bez znaku. Dzięki temu według komputera kolega twierdzący, że w Czeladzi jest `-1` peronów, wcale nie zaniża stanu faktycznego (`0`). Trzeba użyć bezpiecznych porównań z C++20.

Uzupełnij w `main.cpp`:

- **(a)** `Spotkanie`: dopisz domyślny `operator==` (`bool`, `= default`, `const`). Nie dodawaj `<=>` ani `<`: na końcu pliku stoi `static_assert`, który tego pilnuje.
- **(b)** `static_assert`: sprawdź, czy `Spotkanie` spełnia koncept `std::equality_comparable`.
- **(c)** `czy_kolega_zanizyl`: zwróć `true`, gdy liczba peronów podana przez kolegę jest mniejsza niż faktyczna (`perony.size()`). Użyj `std::cmp_less`.
- **(d)** `miesci_sie_na_tablicy`: elektroniczna tablica na dworcu wyświetla numery linii tylko z zakresu `std::uint8_t` (`0-255`). Zwróć `true`, jeśli numer linii się w niej mieści. Użyj `std::in_range`.

**Oczekiwane wyjście:**

```text
[OK]   to samo miejsce i godzina -> spotkanie dojdzie do skutku
[OK]   PKP != autobusowy -> czekacie w roznych miejscach
[OK]   ta sama godzina? nie -> kolega sie spoznil
[OK]   twierdzi -1 peronow, jest 0 -> zanizyl
[OK]   twierdzi 0 peronow, jest 0 -> zgadza sie
[OK]   twierdzi 2 peronow, jest 0 -> zawyzyl, nie zanizyl
[OK]   twierdzi -5 peronow, jest 3 -> zanizyl
[OK]   twierdzi 2 peronow, jest 3 -> zanizyl
[OK]   twierdzi 3 peronow, jest 3 -> zgadza sie
[OK]   linia 0 miesci sie na tablicy
[OK]   linia 100 (do Sosnowca) miesci sie na tablicy
[OK]   linia 255 miesci sie na tablicy
[OK]   linia 256 nie miesci sie na tablicy
[OK]   linia -1 nie miesci sie na tablicy
Wynik: 14/14
```

---

## Zadanie 3 – Wielka plaża w środku miasta...

**Poziom:** Konkretne

![bedzin plaza](img/04.png)

Zagłębiowski Urząd ds. Wypoczynku układa ranking plaż. Są plaże w środku miasta, jest plaża w Będzinie, jest nawet woda (w Będzinie jej nie ma). Ranking działa tak:

1. więcej piasku znaczy wyższe miejsce,
2. przy remisie decyduje nazwa rosnąco (alfabetycznie).

Pole `ma_wode` w rankingu **nie ma znaczenia**. Dlatego "Plaża Będzin" z wodą i "Plaża Będzin" bez wody to w rankingu ta sama plaża: są równoważne, choć nie identyczne. Mniejsza plaża w sensie operatora `<` to **wyższe** miejsce w rankingu.

Uzupełnij w `main.cpp`:

- **(a)** `Plaza`: własny `operator<=>` zwracający `std::weak_ordering`. Najpierw piasek malejąco (odwróć argumenty: `inna.piasek_m2 <=> piasek_m2`), przy remisie nazwa rosnąco. Pole `ma_wode` pomiń.
- **(b)** `Plaza`: `operator==` zgodny z `<=>` (nazwa i piasek, bez `ma_wode`). Własny `<=>` nie generuje `==` automatycznie.
- **(c)** `miejsce_w_rankingu`: posortuj kopię wektora (`std::ranges::sort`), znajdź plażę po nazwie (`std::ranges::find` z projekcją `&Plaza::nazwa`) i zwróć jej miejsce liczone od `1`. Gdy plaży nie ma, zwróć `-1`.

**Oczekiwane wyjście:**

```text
[OK]   operator<=> zwraca weak_ordering
[OK]   wiecej piasku = wyzej (centrum < Bedzin)
[OK]   mniej piasku = nizej (Pogoria > Stawiki)
[OK]   remis piasku -> nazwa rosnaco (Plaza Bedzin < Stawiki)
[OK]   Bedzin z woda i bez wody -> equivalent
[OK]   woda nie ma znaczenia: operator== daje true
[OK]   Plaza Bedzin != Stawiki
[OK]   Wielka Plaza na miejscu 1
[OK]   Plaza Bedzin na miejscu 2
[OK]   Stawiki na miejscu 3
[OK]   Pogoria III na miejscu 4
[OK]   Morze Baltyckie -> -1 (za daleko)
[OK]   pusty ranking -> -1
Wynik: 13/13
```

---

## Zadanie 4 – Powrót z Katowic: jak wrócić do Zagłębia

**Poziom:** Trudne

![sosnowiec](img/05.png)

Byłeś na Mariackiej w Katowicach, ale pora wracać do cywilizacji. Lekkim krokiem, krętą drogą i z ciężką głową idziesz na przystanek autobusowy - przecież jak trzeba wstać rano, to trzeba wstać rano, na tym polega odpowiedzialność. Masz kilka sposobów powrotu do Zagłębia: autobus **808** (na Hutę Katowice – czyli oczywiście do Dąbrowy Górniczej, a nie Katowic), metrolinię **M4** (na Zagórze w Sosnowcu) albo **813** (na Stary Sosnowiec). Każdy sposób ma czas (minuty) i koszt (zł).

Dojazd A jest **lepszy** od B, gdy jest nie gorszy pod żadnym względem (czas i koszt nie większe) i choć w jednym ostro lepszy. Szybka **808** jest droższa niż **M4**, więc tych dwóch **nie da się porównać**: to porządek częściowy (`unordered`). Mniejszy w sensie operatora `<` oznacza **lepszy** dojazd.

Uzupełnij w `main.cpp`:

- **(a)** `Polaczenie`: `operator<=>` zwracający `std::partial_ordering`. Porównaj osobno czas i koszt, potem:
  - oba pola równe: `equivalent`,
  - czas i koszt oba `<=`: `less`,
  - czas i koszt oba `>=`: `greater`,
  - w pozostałych przypadkach: `unordered`.

  Pole `nazwa` jest ignorowane.

- **(b)** `Polaczenie`: `operator==` zgodny z `<=>` (czas i koszt, bez nazwy).
- **(c)** `pareto`: zwróć oferty, których nic nie dominuje (żadna inna oferta nie jest od nich `<`), w oryginalnej kolejności. Użyj `std::ranges::copy_if` z `std::back_inserter`, a w lambdzie `std::ranges::none_of` i sam operator `<`. **Nie sortuj**: przy porządku częściowym `std::sort` to UB. Uwaga na pułapkę: `!(a < b)` **nie** oznacza `a >= b`, bo `a` i `b` mogą być nieporównywalne.
- **(d)** `Portfel`: dopisz `operator<=>(int)` i `operator==(int)`, żeby działało `portfel >= 4` i `4 <= portfel`. Kompilator odwraca argumenty sam, więc wystarczą dwie metody zamiast kilkunastu.

**Oczekiwane wyjście:**

```text
[OK]   operator<=> zwraca partial_ordering
[OK]   808 vs M4: unordered, a <, >, <=, >=, == daja false
[OK]   808 < 808 z opoznieniem (dominuje)
[OK]   808 z opoznieniem > 808
[OK]   M4 < Uber (M4 jest szybsze i tansze)
[OK]   ten sam czas i koszt, inna nazwa -> equivalent i ==
[OK]   808 != 813
Pareto: [M4 (Zagorze)] [808 (Huta Katowice, DG)] [813 (Pogon)] [Rower]
[OK]   pareto: M4 (Zagorze), 808 (Huta Katowice, DG), 813 (Pogon), Rower (w oryginalnej kolejnosci)
[OK]   pareto pustej listy -> pusta
[OK]   dwie rownowazne oferty: obie zostaja
[OK]   portfel >= 4 (stac mnie na bilet)
[OK]   4 <= portfel (odwrocone automatycznie)
[OK]   portfel == 8
[OK]   8 == portfel (odwrocone)
[OK]   portfel != 0
[OK]   portfel < 10
[OK]   10 > portfel (odwrocone)
Wynik: 17/17
```

---

## Zadanie 5 – Harmonogram wiecznych remontów w Sosnowcu

**Poziom:** Praktyczne

![3 maja a to nawet nie jest ona](img/06.png)

W Sosnowcu są dwie pory roku: zima i remont na 3 Maja. Cały harmonogram rozkopów, awarii wody i "tymczasowych" objazdów zastał napisał w C++17 informatyk urzędu, który po roku pracy w tym mieście nie wytrzymał presji, wyjechał w Bieszczady i nie odbiera telefonu. Jego klasa `Termin` ma tylko `==` i `<`, bez `<=>`, i **nie wolno jej zmieniać** – jeśli ją ruszysz, zawali się nie tylko serwerownia, ale i połowa wiaduktów w mieście.

Zgłoszenia sortujemy po kolei: termin, numer ulicy/priorytet, opis problemu.

Uzupełnij w `main.cpp`:

- **(a)** `Zgloszenie`: `operator<=>` z `= default` i **jawną** kategorią `std::strong_ordering`. Z `auto` byłby usunięty, bo `Termin` nie ma `<=>`; z jawną kategorią kompilator zsyntetyzuje go ze starych `==` i `<`. Operator `==` pojawi się sam (przynajmniej on działa bez opóźnień).
- **(b)** `najblizsza_katastrofa`: harmonogram jest posortowany. Znajdź pierwsze zgłoszenie o terminie nie wcześniejszym niż `teraz` wyszukiwaniem binarnym (`std::ranges::lower_bound` z "sondą" `Zgloszenie{teraz, 0, ""}`). Gdy takiego nie ma, zwróć `std::nullopt` (choć w Sosnowcu to raczej teoria).
- **(c)** `unikalne`: zwróć posortowany wektor bez powtórzeń (`std::ranges::sort`, potem `std::ranges::unique` i `erase`). Mieszkańcy zgłaszają tę samą dziurę w jezdni po pięć razy, a urząd nie usuwa duplikatów. Pamiętaj, że algorytmy `std::ranges` nie zmieniają rozmiaru kontenera.
- **(d)** `kolejnosc`: dla pary zgłoszeń zwróć `"wczesniej"`, `"tak samo"` albo `"pozniej"`. Użyj `std::is_lt` i `std::is_eq` na wyniku `<=>`.

**Oczekiwane wyjście:**

```text
[OK]   operator<=> zwraca strong_ordering
[OK]   05:40 < 06:15 (decyduje termin)
[OK]   ta sama godzina: priorytet 7 < priorytet 100
[OK]   23:50 >= 07:30
[OK]   == i != dzialaja (== pojawil sie sam)
Najblizsza katastrofa po 06:00: priorytet 7 -> Dziura w jezdni na Pogoni
[OK]   po 06:00 pierwsza jest dziura na Pogoni o 06:15
[OK]   dokladnie o 06:15 -> jeszcze zdazysz wpasc
[OK]   po 07:31 dopiero nocne rozkopanie ronda
[OK]   po 23:51 cisza (niemozliwe, ale test przechodzi)
[OK]   unikalne: 3 zgloszenia, posortowane
[OK]   unikalne pustego -> puste
[OK]   05:40 vs 06:15 -> wczesniej
[OK]   to samo zgloszenie -> tak samo
[OK]   07:30 vs 06:15 -> pozniej
Wynik: 14/14
```
