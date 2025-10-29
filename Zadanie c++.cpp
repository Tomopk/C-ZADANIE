#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Pozycja {
private:
    string tytul;
    int rokWydania;
    int id;
    static int nastepneId;

public:
    Pozycja(const string& tytul, int rokWydania)
        : tytul(tytul), rokWydania(rokWydania), id(nastepneId++) {}

    string getTytul() const {
        return tytul;
    }

    int getRokWydania() const {
        return rokWydania;
    }

    int getId() const {
        return id;
    }

    void setTytul(const string& nowyTytul) {
        tytul = nowyTytul;
    }

    virtual void wypiszInfo() const = 0;

    virtual ~Pozycja() {}
};

int Pozycja::nastepneId = 1;

class Ksiazka : public Pozycja {
private:
    string autor;
    int liczbaStron;

public:
    Ksiazka(const string& tytul, int rok, const string& autor, int liczbaStron)
        : Pozycja(tytul, rok), autor(autor), liczbaStron(liczbaStron) {}

    Ksiazka(const string& tytul, const string& autor)
        : Ksiazka(tytul, 2024, autor, 100) {}

    Ksiazka(const Ksiazka& inna)
        : Pozycja(inna.getTytul(), inna.getRokWydania()),
          autor(inna.autor),
          liczbaStron(inna.liczbaStron) {
        cout << "Skopiowano ksiazke: " << getTytul() << endl;
    }

    void wypiszInfo() const override {
        cout << "[Książka] ID: " << getId()
             << ", Tytuł: " << getTytul()
             << ", Autor: " << autor
             << ", Rok: " << getRokWydania()
             << ", Stron: " << liczbaStron << endl;
    }

    ~Ksiazka() {
        cout << "Ksiazka «" << getTytul() << "» jest usuwana z systemu." << endl;
    }
};

class Czasopismo : public Pozycja {
private:
    int numer;
    int miesiac;

public:
    Czasopismo(const string& tytul, int rok, int numer, int miesiac)
        : Pozycja(tytul, rok), numer(numer), miesiac(miesiac) {}

    void wypiszInfo() const override {
        cout << "[Czasopismo] ID: " << getId()
             << ", Tytuł: " << getTytul()
             << ", Rok: " << getRokWydania()
             << ", Numer: " << numer
             << ", Miesiąc: " << miesiac << endl;
    }

    ~Czasopismo() {
        cout << "Czasopismo «" << getTytul() << "» jest usuwane z systemu." << endl;
    }
};

class Wypozyczenie {
private:
    Pozycja* pozycja;
    string dataWypozyczenia;
    string czytelnik;

public:
    Wypozyczenie(Pozycja* p, const string& data, const string& czytelnik)
        : pozycja(p), dataWypozyczenia(data), czytelnik(czytelnik) {}

    void wypisz() const {
        cout << "Wypożyczenie: " << pozycja->getTytul()
             << " | Czytelnik: " << czytelnik
             << " | Data: " << dataWypozyczenia << endl;
    }
};

class Biblioteka {
private:
    vector<Pozycja*> kolekcja;

public:
    void dodajPozycje(Pozycja* nowaPozycja) {
        kolekcja.push_back(nowaPozycja);
    }

    void usunPozycje(int id) {
        for (auto it = kolekcja.begin(); it != kolekcja.end(); ++it) {
            if ((*it)->getId() == id) {
                delete *it;
                kolekcja.erase(it);
                cout << "Pozycja o ID " << id << " została usunięta." << endl;
                return;
            }
        }
        cout << "Nie znaleziono pozycji o ID " << id << "." << endl;
    }

    Pozycja* znajdzPozycje(int id) {
        for (auto* p : kolekcja) {
            if (p->getId() == id) {
                return p;
            }
        }
        return nullptr;
    }

    void wypiszWszystko() const {
        cout << endl << "=== Zawartość biblioteki ===" << endl;
        for (const auto* p : kolekcja) {
            p->wypiszInfo();
        }
    }

    ~Biblioteka() {
        for (auto* p : kolekcja) {
            delete p;
        }
        kolekcja.clear();
        cout << "Biblioteka została zamknięta i pamięć zwolniona." << endl;
    }
};

int main() {
    Biblioteka b;

    b.dodajPozycje(new Ksiazka("Wiedźmin", 1990, "A. Sapkowski", 350));
    b.dodajPozycje(new Ksiazka("Pan Tadeusz", "A. Mickiewicz"));
    b.dodajPozycje(new Czasopismo("National Geographic", 2023, 5, 10));

    b.wypiszWszystko();

    cout << endl << "Usuwanie pozycji o ID 2..." << endl;
    b.usunPozycje(2);

    b.wypiszWszystko();

    Pozycja* p = b.znajdzPozycje(1);
    if (p != nullptr) {
        Wypozyczenie w(p, "2025-10-29", "Jan Kowalski");
        w.wypisz();
    }

    cout << endl << "Koniec programu." << endl;
    return 0;
}
