#include <concepts>
#include <cstdint>
#include <iostream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// ---------------------------------------------------------------------------
// Zadanie 2 – Spotkanie na dworcu w Czeladzi
//
// Część A: spotkanie dochodzi do skutku, gdy dwie osoby wskazały to samo miejsce
//          i godzinę. Pytanie, które spotkanie jest "mniejsze", nie ma sensu,
//          więc potrzebna jest tylko równość, bez <, >, <= i >=.
// Część B: bezpieczne porównywanie int z size_t (pułapka signed/unsigned).
//
// (a) Spotkanie: domyślny operator== (bez operator<=>).
// (b) static_assert: Spotkanie spełnia std::equality_comparable.
// (c) czy_kolega_zanizyl: czy liczba peronów podana przez kolegę jest mniejsza
//     niż faktyczna liczba peronów (std::cmp_less zamiast zwykłego <).
// (d) miesci_sie_na_tablicy: czy numer linii mieści się w uint8_t (std::in_range).
// ---------------------------------------------------------------------------

struct Spotkanie {
    std::string miasto;
    std::string miejsce; // np. "dworzec PKP", "dworzec autobusowy"
    int godzina;

    // TODO: (a) domyślny operator== (bool, = default)
};

// TODO: (b) static_assert(std::equality_comparable<Spotkanie>);

// Kolega twierdzi, że na dworcu jest `twierdzi` peronów. Zwraca true, gdy twierdzi
// mniej, niż faktycznie jest (perony.size()). Uwaga: kolega potrafi twierdzić, że jest ich -1.
bool czy_kolega_zanizyl(int twierdzi, const std::vector<std::string>& perony) {
    // TODO: (c) std::cmp_less(twierdzi, perony.size())
    static_cast<void>(twierdzi); // usuń tę linię po implementacji
    static_cast<void>(perony);   // usuń tę linię po implementacji
    return false;
}

// Elektroniczna tablica na dworcu wyświetla numery linii od 0 do 255 (uint8_t).
bool miesci_sie_na_tablicy(int numer_linii) {
    // TODO: (d) std::in_range<std::uint8_t>(...)
    static_cast<void>(numer_linii); // usuń tę linię po implementacji
    return false;
}

// ---------------------------------------------------------------------------
// Testy - NIE MODYFIKUJ
// ---------------------------------------------------------------------------
namespace {
int zaliczone = 0;
int wszystkie = 0;

void sprawdz(bool warunek, const std::string& opis) {
    ++wszystkie;
    if (warunek) {
        ++zaliczone;
    }
    std::cout << (warunek ? "[OK]   " : "[BLAD] ") << opis << '\n';
}

// Pomocnicze: gdy operator jeszcze nie istnieje, zwracają false zamiast błędu
// kompilacji. Dzięki temu szkielet kompiluje się od razu.
template <class A, class B>
bool rowne([[maybe_unused]] const A& a, [[maybe_unused]] const B& b) {
    if constexpr (requires { a == b; }) { return a == b; } else { return false; }
}
template <class A, class B>
bool rozne([[maybe_unused]] const A& a, [[maybe_unused]] const B& b) {
    if constexpr (requires { a != b; }) { return a != b; } else { return false; }
}
template <class A, class B>
bool mniejsze([[maybe_unused]] const A& a, [[maybe_unused]] const B& b) {
    if constexpr (requires { a < b; }) { return a < b; } else { return false; }
}
template <class A, class B>
bool mniejsze_rowne([[maybe_unused]] const A& a, [[maybe_unused]] const B& b) {
    if constexpr (requires { a <= b; }) { return a <= b; } else { return false; }
}
template <class A, class B>
bool wieksze([[maybe_unused]] const A& a, [[maybe_unused]] const B& b) {
    if constexpr (requires { a > b; }) { return a > b; } else { return false; }
}
template <class A, class B>
bool wieksze_rowne([[maybe_unused]] const A& a, [[maybe_unused]] const B& b) {
    if constexpr (requires { a >= b; }) { return a >= b; } else { return false; }
}
template <class A, class B, class Kat>
bool uporzadkowanie([[maybe_unused]] const A& a, [[maybe_unused]] const B& b, [[maybe_unused]] Kat oczekiwane) {
    if constexpr (requires { (a <=> b) == oczekiwane; }) { return (a <=> b) == oczekiwane; } else { return false; }
}
template <class T, class Kat>
bool kategoria_to() {
    if constexpr (requires(const T& x) { x <=> x; }) {
        return std::is_same_v<decltype(std::declval<const T&>() <=> std::declval<const T&>()), Kat>;
    } else {
        return false;
    }
}
} // namespace

// Spotkania nie da się uporządkować. Jeśli to się nie kompiluje, dopisałeś <=> lub <.
static_assert(!std::totally_ordered<Spotkanie>, "Spotkanie ma miec tylko == i !=, bez <, >, <=, >=");

int main() {
    const Spotkanie ja{"Czeladz", "dworzec PKP", 16};
    const Spotkanie kolega{"Czeladz", "dworzec PKP", 16};
    const Spotkanie rozsadny{"Czeladz", "dworzec autobusowy", 16};
    const Spotkanie spozniony{"Czeladz", "dworzec PKP", 17};

    sprawdz(rowne(ja, kolega), "to samo miejsce i godzina -> spotkanie dojdzie do skutku");
    sprawdz(rozne(ja, rozsadny), "PKP != autobusowy -> czekacie w roznych miejscach");
    sprawdz(rozne(ja, spozniony), "ta sama godzina? nie -> kolega sie spoznil");

    const std::vector<std::string> czeladz_pkp{}; // dworca PKP w Czeladzi nie ma
    const std::vector<std::string> sosnowiec_glowny{"peron 1", "peron 2", "peron 3"};

    sprawdz(czy_kolega_zanizyl(-1, czeladz_pkp), "twierdzi -1 peronow, jest 0 -> zanizyl");
    sprawdz(!czy_kolega_zanizyl(0, czeladz_pkp), "twierdzi 0 peronow, jest 0 -> zgadza sie");
    sprawdz(!czy_kolega_zanizyl(2, czeladz_pkp), "twierdzi 2 peronow, jest 0 -> zawyzyl, nie zanizyl");
    sprawdz(czy_kolega_zanizyl(-5, sosnowiec_glowny), "twierdzi -5 peronow, jest 3 -> zanizyl");
    sprawdz(czy_kolega_zanizyl(2, sosnowiec_glowny), "twierdzi 2 peronow, jest 3 -> zanizyl");
    sprawdz(!czy_kolega_zanizyl(3, sosnowiec_glowny), "twierdzi 3 peronow, jest 3 -> zgadza sie");

    sprawdz(miesci_sie_na_tablicy(0), "linia 0 miesci sie na tablicy");
    sprawdz(miesci_sie_na_tablicy(100), "linia 100 (do Sosnowca) miesci sie na tablicy");
    sprawdz(miesci_sie_na_tablicy(255), "linia 255 miesci sie na tablicy");
    sprawdz(!miesci_sie_na_tablicy(256), "linia 256 nie miesci sie na tablicy");
    sprawdz(!miesci_sie_na_tablicy(-1), "linia -1 nie miesci sie na tablicy");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
