# Zad4-MIMUW
Wprowadzenie
Przyjmijmy następujące definicje:

obiekt: dana w pamięci dynamicznej programu (w języku C to struktura w bloku pamięci zarezerwowanym funkcją malloc()),

zmienna statyczna: zmienna zadeklarowana w programie (w języku C to zmienna globalna lub zmienna lokalna funkcji, nie mamy tu na myśli zmiennej z modyfikatorem static),

zmienna dynamiczna: zmienna obiektu, nazywana też jego atrybutem (w języku C to pola struktury w pamięci dynamicznej),

obiekt żywy: obiekt, do którego program ma dostęp,

obiekt martwy: obiekt, który nie jest żywy (w języku C pozostawienie w pamięci obiektu martwego jest błędem nazywanym wyciekiem pamięci).

Dla uproszczenia zakładamy, że wartością każdej zmiennej, statycznej lub dynamicznej, jest obiekt lub brak obiektu (w języku C reprezentacją braku obiektu jest NULL).

Realizacje niektórych języków programowania mają wbudowany algorytm automatycznego zarządzania pamięcią, nazywany odśmiecaczem. Algorytm ten wykrywa obiekty martwe i zwalnia pamięć przez nie zajmowaną. Odśmiecacz może być uruchamiany automatycznie, co pewien czas, lub ręcznie, za pomocą instrukcji w programie. W tym zadaniu odśmiecacz uruchamiamy ręcznie.

Oto przykład algorytmu odśmiecacza:

umieść w puli obiektów żywych te obiekty, które są wartościami zmiennych statycznych,

dopóki w puli obiektów żywych jest obiekt z atrybutem, którego wartością jest obiekt nie będący jeszcze w puli obiektów żywych, przenieś obiekt, który jest wartością tego atrybutu, do puli obiektów żywych,

pamięć zajmowaną przez obiekty, które nie znalazły się w puli obiektów żywych, uznaj za wolną.

Polecenie
Napisz program, który czyta i wykonuje ciąg poleceń przypisania i odśmiecania.

Polecenia przypisania działają na 26 zmiennych statycznych i na obiektach. Nazwy zmiennych statycznych są małymi literami od a do z. Każdy obiekt ma dwa atrybuty o numerach 0 i 1. Wartością zmiennej, statycznej lub dynamicznej, czyli atrybutu, może być obiekt lub brak obiektu. Początkową wartością każdej zmiennej jest brak obiektu.

Polecenie przypisania nadaje wartość zmiennej. Przypisywaną wartością może być wartość zmiennej, brak obiektu lub nowo utworzony obiekt.

Przypisanie obiektu będącego wartością jednej zmiennej na inną zmienną nie tworzy kopii tego obiektu. Po przypisaniu wartością obu zmiennych jest ten sam obiekt. Działa to tak, jak przypisanie wskaźników w języku C.

Program wykrywa polecenia próbujące odwołać się do atrybutu wartości, która nie jest obiektem, tylko jego brakiem. W języku C odpowiadałoby to obliczeniu lub zmianie wartości wyrażenia a->x z wartością a równą NULL. Po wykryciu takiego polecenia, program pisze na wyjście liczbę -n, gdzie n to numer kolejny polecenia, liczony w danych wejściowych od 1. Następnie program kończy pracę.

Polecenie odśmiecania usuwa obiekty martwe i pisze na wyjście liczbę odśmieconych obiektów.

Postać danych
Dane programu to ciąg wierszy. W każdym wierszu jest jedno polecenie.

Polecenie jest słowem języka opisanego gramatyką, z symbolem początkowym <polecenie>, w rozszerzonej notacji BNF:


polecenie ::= odśmiecanie | przypisanie

odśmiecanie ::= "#"

przypisanie ::= lewa "=" prawa

lewa ::= zmienna

prawa ::= zmienna | brak | nowy

zmienna ::= statyczna | dynamiczna

statyczna ::= "a" | ... | "z"

dynamiczna::= zmienna atrybut

atrybut ::= "0" | "1"

brak ::= "$"

nowy ::= "@"

We fragmencie wykropkowanym są produkcje z literami od b do y.


Oprócz znaków odpowiadających symbolom końcowym gramatyki, w wierszu polecenia nie może być żadnych innych znaków, nawet spacji.

Polecenie # uruchamia odśmiecacz.

Polecenie przypisania nadaje zmiennej po lewej stronie znaku = wartość wyrażenia, które jest po prawej stronie znaku =.

Wartością przypisywaną jest:

wartość zmiennej,

brak obiektu, reprezentowany przez $,

nowo utworzony obiekt, reprezentowany przez @.

Postać wyniku
Dla każdego wykonanego polecenia odśmiecania program pisze wiersz z liczbą odśmieconych obiektów.

Dla polecenia przypisania próbującego odwołać się do atrybutu wartości, która jest brakiem obiektu, program pisze wiersz z liczbą -n, gdzie n to numer polecenia liczony od 1. Po wykryciu takiej próby program kończy działanie, więc liczba ujemna może wystąpić w wyniku programu co najwyżej raz - na końcu.
