# Podstawy zaawansowanego C++ — AGH 2026/2027

Repozytorium zawiera materiały przygotowywane przez studentów w ramach przedmiotu **Podstawy zaawansowanego C++**
(materiały na zajęcia laboratoryjne oraz zestawienie projektów) na Wydziale Elektrotechniki, Automatyki, Informatyki i Inżynierii Biomedycznej AGH
(kierunek Informatyka i Systemy Inteligentne, rok akademicki 2026/2027).
Przedmiot kontynuuje naukę C++ po semestrze języka C oraz po podstawowym kursie C++.

Sylabus: <https://sylabusy.agh.edu.pl/pl/document/ef798e14-2263-488e-a429-71429f8e2d72.pdf>

## Cel przedmiotu

Przedmiot ma stworzyć warunki, w których uczestnik może dojść do poziomu „seniora" w wybranym obszarze C++.
W praktyce oznacza to, że:

- materiałów nie dostajemy w gotowej formie, tylko szukamy ich samodzielnie;
- zespół przygotowujący dane zagadnienie opracowuje materiały do nauki, zadania na zajęcia oraz quiz ABCD;
- na zajęciach ten zespół pomaga pozostałym („juniorom") rozwiązywać zadania, tak aby rozumieli to, co robią,
  a nie tylko uzyskali działający kod;
- w części projektowej każdy (albo zespół, za zgodą prowadzącego) realizuje własny projekt, najlepiej coś, co i tak
  chciał(a)by zrobić dla zainteresowań lub własnych potrzeb; lista projektów w repozytorium pozwala zobaczyć,
  co robią inni, i służy jako inspiracja dla kolejnych roczników;
- C++ rozwija się szybko (nowe standardy zmieniają zarówno język, jak i bibliotekę standardową),
  więc samo opanowanie obecnej wersji języka nie wystarcza. Potrzebna jest umiejętność samodzielnego uczenia się.

Szczegółowe uzasadnienie kryteriów w [oddzielnym pliku](docs/why-these-criteria.md).

## Po co to repozytorium

Repozytorium ma sprawić, że uczestnicy zajęć będą mieli dostęp do materiałów swoich koleżanek i kolegów
także w przyszłości, kiedy będą ich potrzebować.
Wiele z omawianych zagadnień nie doczekało się w internecie dobrego, zwartego opracowania w pojedynczym artykule,
dlatego takie materiały mają wartość same w sobie. Teksty wygenerowane przez AI są zwykle zbyt szczegółowe
i słabo nadają się do nauki; materiały dopracowane w wielu iteracjach przez ludzi bywają znacznie przystępniejsze.
Zachęcamy do korzystania z nich także poza AGH.

## Co można dodać do repozytorium

Są dwa rodzaje wkładu, z osobnymi zasadami i osobnymi szablonami pull requesta:

| Rodzaj | Co dodajemy | Gdzie | Zasady |
|--------|-------------|-------|--------|
| Materiały na zajęcia laboratoryjne | materiały do nauki, zadania, quiz | `group-N/NN_name/` | sekcja „Jak dodać materiały na zajęcia laboratoryjne" |
| Projekt | krótki wpis z odnośnikiem do własnego repozytorium | `projects/group-N/nazwa.md` | [projects/README.md](projects/README.md) |

## Jak dodać materiały na zajęcia laboratoryjne

Materiały trafiają do repozytorium **wyłącznie przez pull requesty**. Nie mamy uprawnień do zapisu w tym
repozytorium, więc pracujemy na własnej kopii (forku).

1. Zrób fork repozytorium i sklonuj go lokalnie.
2. Utwórz osobny branch o nazwie zgodnej z katalogiem, np. `group-1/01_modules`.
3. Dodaj katalog zgodnie ze strukturą opisaną poniżej.
4. Otwórz pull request do gałęzi `master` tego repozytorium. Tytuł PR: `[group-N] NN_english_name`,
   np. `[group-1] 01_modules`.
5. W opisie pull requesta uzupełnij szablon (dla materiałów ładuje się automatycznie): przed utworzeniem PR
   wpisz dane w polach tekstowych (zagadnienie, grupa, autorzy, środowisko kompilacji). Nie usuwaj wierszy
   checklisty `- [ ]`. Po utworzeniu PR GitHub wyświetli je jako klikalne pola — zaznacz wtedy właściwe
   pozycje, w tym **oświadczenie autorów** (patrz niżej). Pola opcjonalne możesz zostawić puste.
   Pull request bez zaznaczonego oświadczenia nie zostanie włączony do repozytorium; po zaznaczeniu pól
   kontrola uruchomi się ponownie automatycznie.
6. Poprawki wprowadzaj kolejnymi commitami na tym samym branchu; pull request zaktualizuje się automatycznie.
7. Do commitów nie trzeba używać prawdziwego imienia i nazwiska.
8. Osoba, która nie chce korzystać z usług Microsoftu (w tym GitHuba), może poprosić koleżankę lub kolegę
   o wysłanie pull requesta w jej imieniu, pod warunkiem że zostaną uzyskane wszystkie wymagane zgody autorów.

Tabelę z programem zajęć (poniżej) aktualizuje prowadzący po włączeniu pull requesta.
Prosimy, aby nie modyfikować jej we własnych pull requestach, ponieważ prowadzi to do konfliktów.

### Struktura katalogów

```
group-<N>/<NN>_<english_name>/
├── materialy/ lub materialy.md    materiały do nauki
├── zadania/ lub zadania.md        zadania na zajęcia
└── quiz.*                         quiz ABCD w formacie np. Markdown, ale też może być jeden z formatów Moodle np.: GIFT
```

`<N>` to numer grupy, `<NN>` to dwucyfrowy numer zagadnienia, a nazwę angielską
należy wziąć z tabeli w sekcji „Program zajęć". Zależnie od przygotowanej formy oddajemy pojedynczy plik
albo katalog z plikami (np. materiały zapisane w jednym pliku oddajemy jako `materialy.md`).
Przykład dla grupy 1:

```
group-1/01_modules/
```

### Wymagania dotyczące zawartości

- **Materiały** prowadzą od podstaw (po co to jest, gdzie się przydaje, jakie problemy rozwiązuje),
  przez przykłady użycia (od najprostszych do praktycznych), po ciekawostki dla zainteresowanych.
  Powinny być zrozumiałe dla osoby, która nie zna tematu.
- **Zadania** da się wykonać bez pomocy AI, wyłącznie na podstawie przygotowanych materiałów.
  Przykłady i zadania powinny działać także na starszych kompilatorach, dlatego jako bazowy standard
  przyjmujemy C++20. Jeśli coś wymaga nowszego standardu, należy to wyraźnie zaznaczyć.
- **Quiz** ma format GIFT, zgodny z przygotowanymi materiałami. Pytania powinny wymagać znajomości materiału,
  tzn. nie mogą dawać się rozstrzygnąć samym zdrowym rozsądkiem.
- Cały kod (identyfikatory, napisy, nazwy plików) piszemy po angielsku. Komentarze mogą być po polsku.
- Każdy przykład kodu powinien zostać skompilowany i uruchomiony przed wysłaniem pull requesta.
  W opisie PR podaj kompilator, jego wersję i użyty standard.
- Źródła (dokumentacja, [cppreference](https://en.cppreference.com), dokumentacja Boost, artykuły, literatura
  z sylabusa) podajemy w formie linków lub odnośników bibliograficznych.
  Fragmenty cudzych tekstów można cytować wyłącznie w zakresie dozwolonym prawem, z podaniem źródła.
- W treści zadań nie umieszczamy szkodliwych poleceń ukierunkowanych na narzędzia AI (prompt injection),
  np. takich, które prowadziłyby do usuwania plików. Humorystyczne sugestie w rodzaju nazw zmiennych są dopuszczalne.

Błędy w materiałach (np. niekompilujące się przykłady) obniżają ocenę zespołu. Mają też znaczenie praktyczne,
bo wprowadzają w błąd pozostałych uczestników zajęć i kolejne roczniki.

### Automatyczne sprawdzanie pull requestów

Każdy pull request jest sprawdzany automatycznie (zakładka *Checks* w PR). Sprawdzane są m.in.: tytuł PR,
to, czy zmieniacie tylko własny katalog i tylko jedno zagadnienie z tabeli „Program zajęć", czy opis PR jest
uzupełniony (pola, oświadczenie autorów, deklaracja użycia AI), czy zaznaczone elementy w sekcji „Zawartość"
faktycznie są w katalogu, oraz podstawowa higiena plików (brak plików binarnych i archiwów, rozsądny rozmiar).
W projektach dodatkowo sprawdzany jest wpis (pola, `https://`, brak `TODO`) oraz to, czy repozytorium projektu jest
publiczne i ma `README.md`.

Osobny, tylko ostrzegawczy krok próbuje skompilować przykłady (`g++ -std=c++20 -fsyntax-only`) z bloków ```` ```cpp ````
w plikach `.md` oraz z plików `.cpp`. Niepełny fragment można pominąć komentarzem `<!-- nie-kompiluj -->` w linii
przed blokiem, a wymagany nowszy standard zaznaczyć komentarzem `<!-- std=c++23 -->`. Kod z modułami jest pomijany.

Po poprawce (nowy commit albo edycja opisu PR) sprawdzenie uruchamia się ponownie. Czerwony znaczek nie oznacza
odrzucenia pracy, tylko listę rzeczy do poprawienia. Pierwszy PR od nowej osoby może czekać na zatwierdzenie
uruchomienia przez prowadzącego.

## Oświadczenie autorów i licencja

Aby materiały mogły być bezpiecznie używane i rozwijane, każdy pull request z materiałami na zajęcia laboratoryjne
musi zawierać oświadczenie autorów (szablon pojawia się automatycznie w opisie PR).
Wpisów o projektach dotyczy osobna, prostsza zgoda (patrz [projects/README.md](projects/README.md)). Pull request otwiera osoba działająca za zgodą wszystkich
współautorów. Treść oświadczenia:

1. Jesteśmy autorami przesyłanych materiałów. Z cudzych utworów korzystamy wyłącznie w sposób zgodny z prawem
   (cytat, link, utwór udostępniony na licencji pozwalającej na dalsze rozpowszechnianie) i wskazujemy źródła.
2. Materiały nie naruszają praw autorskich osób trzecich. W szczególności nie przekazujemy treści
   pochodzących z płatnych kursów, szkoleń ani innych źródeł o ograniczonym dostępie bez zgody ich właściciela.
3. Wyrażamy zgodę na nieodpłatne wykorzystywanie materiałów na potrzeby dowolnych zajęć:
   przez koleżanki i kolegów z grupy, roku i uczelni oraz przez inne osoby w Polsce i poza nią.
4. Wyrażamy zgodę na modyfikowanie i rozwijanie materiałów w przyszłości przez inne osoby, w tym prowadzącego.
   Historia zmian jest przechowywana przez system kontroli wersji.
5. Materiały udostępniamy na licencji [Creative Commons Uznanie autorstwa — Na tych samych warunkach 4.0
   (CC BY-SA 4.0)](https://creativecommons.org/licenses/by-sa/4.0/deed.pl).

Licencja CC BY-SA 4.0 pozwala każdemu kopiować, modyfikować, łączyć i rozpowszechniać materiały (także w innych
kursach), pod warunkiem wskazania autorstwa i udostępniania opracowań na tych samych warunkach.

### Dodatkowa, dobrowolna zgoda na użycie w kursie publicznym

Prowadzący może w przyszłości przygotować publicznie dostępny kurs zaawansowanego C++ na zewnętrznej platformie
edukacyjnej, w oparciu o najlepsze materiały, zadania i pomysły z kolejnych edycji zajęć. Platformy te mogą
wymagać innej licencji niż CC BY-SA 4.0. Dlatego szablon PR zawiera **opcjonalne** pole, którym autorzy mogą
dodatkowo zezwolić na wykorzystanie swoich materiałów (w całości lub w części, także w niezmienionej formie)
w takim kursie, na warunkach licencji wymaganych przez platformę i z zachowaniem informacji o autorstwie.

Zgoda jest w pełni dobrowolna. Jej brak nie wpływa na ocenę ani na włączenie pull requesta; materiały pozostają
wtedy wyłącznie na licencji CC BY-SA 4.0. Pomysły (np. koncepcja zadania) nie podlegają ochronie prawnoautorskiej,
więc ta zgoda dotyczy tylko przejmowania gotowych tekstów, kodu i pytań quizu.

Autorstwo można wskazać loginem GitHub lub, według uznania, imieniem i nazwiskiem w nagłówku pliku z materiałami.
Jest to opcjonalne, ale historia commitów i tak zachowa informację o autorach.

## Projekty

Zestawienie projektów studentów jest w pliku [projects/README.md](projects/README.md). Repozytorium nie przechowuje
kodu projektów, tylko odnośniki i krótkie opisy: nazwę, link do repozytorium, użyte biblioteki (z linkami)
i jedno–dwa zdania o tym, czym jest program i do czego służy. Kod pozostaje w Waszych repozytoriach, na licencji,
którą sami wybierzecie. Dodanie wpisu jest dobrowolne i nie wpływa na zaliczenie projektu.
Instrukcja dodawania wpisu znajduje się w [projects/README.md](projects/README.md).

## Program zajęć

Nazwy katalogów w kolumnie „Katalog" należy stosować dokładnie w podanej postaci.
Oznaczenia [I] i [II] pochodzą z sylabusa.

| Lp. | Zagadnienie | Katalog | Blok | Materiały |
|----:|-------------|---------|:----:|-----------|
| 1 | Moduły w C++ | `01_modules` | I | _brak, oczekuje na PR_ |
| 2 | Czas w C++: `std::chrono` | `02_chrono` | I | _brak, oczekuje na PR_ |
| 3 | Literały znakowe | `03_character_literals` | I | [materiały gr2](group-2/03_character_literals.pdf) |
| 4 | Szablony: variadic templates i fold expressions | `04_variadic_templates_and_fold_expressions` | II | _brak, oczekuje na PR_ |
| 5 | Metaprogramowanie | `05_metaprogramming` | II | _brak, oczekuje na PR_ |
| 6 | Perfect forwarding | `06_perfect_forwarding` | I | _brak, oczekuje na PR_ |
| 7 | Cechy typów (`type_traits`) | `07_type_traits` | I | _brak, oczekuje na PR_ |
| 8 | Koncepty | `08_concepts` | II | _brak, oczekuje na PR_ |
| 9 | Zakresy (`ranges`) | `09_ranges` | II | _brak, oczekuje na PR_ |
| 10 | `std::expected` | `10_expected` | I | _brak, oczekuje na PR_ |
| 11 | `std::variant` | `11_variant` | I | _brak, oczekuje na PR_ |
| 12 | `std::bind` vs generyczne lambdy | `12_bind_vs_generic_lambdas` | II | [materiały gr 2](group-2/12_bind_vs_generic_lambdas/materialy/README.md), [materiały gr 3](group-3/12_bind_vs_generic_lambdas/materials.md) |
| 13 | Kontenery i widoki | `13_containers_and_views` | II | _brak, oczekuje na PR_ |
| 14 | Porównywanie | `14_comparison` | I | [zadania gr2](group-2/14_comparison/zadania/README.md) |
| 15 | Biblioteka Boost | `15_boost` | II | _brak, oczekuje na PR_ |
| 16 | Testy jednostkowe | `16_unit_testing` | II | _brak, oczekuje na PR_ |

Zagadnień jest 16, a zajęć laboratoryjnych 14, dlatego część zajęć obejmuje więcej niż jedno zagadnienie.

## Licencja

Treści w tym repozytorium są udostępniane na licencji
[CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/deed.pl) (pełny tekst w pliku `LICENSE`),
chyba że w danym katalogu zaznaczono inaczej i wynika to z licencji użytych źródeł.
Autorzy mogą dodatkowo udzielić zgody opisanej w sekcji „Dodatkowa, dobrowolna zgoda na użycie w kursie publicznym".

Kod projektów wymienionych w zestawieniu nie jest częścią tego repozytorium i podlega licencjom wybranym przez
jego autorów. Same wpisy (nazwa, odnośnik, krótki opis) są udostępniane na tej samej licencji co reszta repozytorium.
