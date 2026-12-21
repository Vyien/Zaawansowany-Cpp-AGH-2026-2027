#include <algorithm>
#include <compare>
#include <iostream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// ---------------------------------------------------------------------------
// Zadanie 1 – Kontrola paszportowa
//
// (a) Data: popraw kolejność pól i dopisz JEDEN operator<=> z = default
//     (typ zwracany: auto). Domyślny <=> porównuje pola po kolei, od góry.
// (b) static_assert: Data <=> Data zwraca std::strong_ordering.
// (c) czy_wazny: ważność do dzisiejszego dnia włącznie.
// (d) najwczesniej_wygasa: najwcześniejsza data z wektora (std::ranges).
// ---------------------------------------------------------------------------

struct Data {
    // TODO: (a) ustaw kolejność pól: od najważniejszego (rok) do najmniej ważnego
    int dzien;
    int miesiac;
    int rok;

    // TODO: (a) jeden operator<=> z = default, typ zwracany auto
};

// TODO: (b) static_assert: decltype(Data{} <=> Data{}) to std::strong_ordering

bool czy_wazny(const Data& wazny_do, const Data& dzis) {
    // TODO: (c) ważny, gdy wazny_do nie jest wcześniejsza niż dzis (ostatni dzień się liczy).
    //       Użyj tylko operatorów porównania, bez porównywania pól ręcznie.
    static_cast<void>(wazny_do); // usuń tę linię po implementacji
    static_cast<void>(dzis);     // usuń tę linię po implementacji
    return false;
}

Data najwczesniej_wygasa(const std::vector<Data>& paszporty) {
    // TODO: (d) pusty wektor: wynik Data{}.
    // TODO: (d) najmniejsza data, jednym wywołaniem std::ranges::min_element.
    static_cast<void>(paszporty); // usuń tę linię po implementacji
    return Data{};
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

Data data_z(int rok, int miesiac, int dzien) {
    Data x{};
    x.rok = rok;
    x.miesiac = miesiac;
    x.dzien = dzien;
    return x;
}
} // namespace

int main() {
    const Data d1 = data_z(2027, 3, 14);
    const Data d2 = data_z(2027, 12, 1);
    const Data d3 = data_z(2027, 3, 14);
    const Data d4 = data_z(2028, 1, 1);

    sprawdz(rowne(d1, d3), "14.03.2027 == 14.03.2027");
    sprawdz(rozne(d1, d2), "14.03.2027 != 01.12.2027");
    sprawdz(mniejsze(d1, d2), "14.03.2027 < 01.12.2027 (miesiac wazniejszy niz dzien)");
    sprawdz(wieksze(d4, d2), "01.01.2028 > 01.12.2027 (rok wazniejszy niz miesiac)");
    sprawdz(mniejsze_rowne(d1, d3), "14.03.2027 <= 14.03.2027");
    sprawdz(wieksze_rowne(d4, d1), "01.01.2028 >= 14.03.2027");

    sprawdz(czy_wazny(data_z(2027, 6, 1), data_z(2027, 5, 31)), "wazny do 01.06, dzis 31.05 -> wpuszczony");
    sprawdz(czy_wazny(data_z(2027, 6, 1), data_z(2027, 6, 1)), "ostatni dzien waznosci -> jeszcze wpuszczony");
    sprawdz(!czy_wazny(data_z(2027, 6, 1), data_z(2027, 6, 2)), "dzien po terminie -> zawrocony");

    const Data najwczesniej = najwczesniej_wygasa({d4, d2, d1});
    std::cout << "Najwczesniej wygasa: " << najwczesniej.dzien << '.' << najwczesniej.miesiac << '.'
              << najwczesniej.rok << '\n';
    sprawdz(rowne(najwczesniej, d1), "najwczesniej wygasa 14.03.2027");
    sprawdz(rowne(najwczesniej_wygasa({}), Data{}), "pusty wektor -> Data{}");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
