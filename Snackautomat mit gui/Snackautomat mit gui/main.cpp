

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <random>
#include <limits>

using namespace std;

enum class SnackTyp {
    Schokoriegel = 0,
    Chips,
    Kekse,
    Wasser,
    EnergyDrink,
    AnzahlSnacks
};


enum class Kaufergebnis {
    Erfolg,
    NichtGenugGeld,
    Ausverkauft,
    UngueltigeNummer
};


struct Snack {
    SnackTyp    typ;
    string name;
    double      preis;
    int         bestand;
};


    string snackNameZuTyp(SnackTyp typ) {
    switch (typ) {
        case SnackTyp::Schokoriegel: return "Schokoriegel";
        case SnackTyp::Chips:        return "Chips";
        case SnackTyp::Kekse:        return "Kekse";
        case SnackTyp::Wasser:       return "Wasser";
        case SnackTyp::EnergyDrink:  return "Energy Drink";
        default:                     return "Unbekannt";
    }
}


double snackPreisZuTyp(SnackTyp typ) {
    switch (typ) {
        case SnackTyp::Schokoriegel: return 1.20;
        case SnackTyp::Chips:        return 1.80;
        case SnackTyp::Kekse:        return 1.00;
        case SnackTyp::Wasser:       return 0.90;
        case SnackTyp::EnergyDrink:  return 2.20;
        default:                     return 0.0;
    }
}


double eingabeZahlLesen(const string& prompt) {
    double wert;
    while (true) {
        cout << prompt;
        if (cin >> wert && wert >= 0) {
            return wert;
        }
        cout << "  -> Ungültige Eingabe. Bitte eine positive Zahl eingeben.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int eingabeGanzzahlLesen(const string& prompt) {
    int wert;
    while (true) {
        cout << prompt;
        if (cin >> wert) {
            return wert;
        }
        cout << "  -> Ungültige Eingabe. Bitte eine ganze Zahl eingeben.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}


void automatAnzeigen(const vector<Snack>& snacks) {
    cout << "\n==================== SNACKAUTOMAT ====================\n";
    cout << left
              << setw(4)  << "Nr."
              << setw(20) << "Snack"
              << setw(12) << "Preis"
              << setw(12) << "Verfügbar" << "\n";
    cout << "-------------------------------------------------------\n";

    for (size_t i = 0; i < snacks.size(); ++i) {
        const Snack& s = snacks[i];
        cout << left
                   << setw(4)  << (i + 1)
                   << setw(20) << s.name
                   << setw(12) << (to_string(s.preis).substr(0, 4) + " EUR");

        if (s.bestand > 0) {
            cout << setw(12) << s.bestand;
        } else {
            cout << setw(12) << "AUSVERKAUFT";
        }
        cout << "\n";
    }
    cout << "=========================================================\n";
    cout << " 0 = Automat verlassen / beenden\n";
    cout << "=========================================================\n";
}


Kaufergebnis kaufeSnack(Snack& snack,
                        double eingeworfen,
                        std::vector<SnackTyp>& gekaufteListe,
                        double& wechselgeldAusgabe) {
    if (snack.bestand <= 0) {
        return Kaufergebnis::Ausverkauft;
    }
    if (eingeworfen < snack.preis) {
        return Kaufergebnis::NichtGenugGeld;
    }

    snack.bestand--;
    gekaufteListe.push_back(snack.typ);
    wechselgeldAusgabe = eingeworfen - snack.preis;
    return Kaufergebnis::Erfolg;
}

int main() {
    
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> bestandVerteilung(5, 10);

    vector<Snack> snacks;
    const int anzahlSnackSorten = static_cast<int>(SnackTyp::AnzahlSnacks);

    for (int i = 0; i < anzahlSnackSorten; ++i) {
        SnackTyp typ = static_cast<SnackTyp>(i);
        snacks.push_back(Snack{
            typ,
            snackNameZuTyp(typ),
            snackPreisZuTyp(typ),
            bestandVerteilung(gen)
        });
    }

    vector<SnackTyp> gekauft;

    cout << "Willkommen am Snackautomaten!\n";

    bool läuft = true;
    while (läuft) {
        automatAnzeigen(snacks);

        int auswahl = eingabeGanzzahlLesen("Bitte Snack-Nummer wählen (0 zum Beenden): ");

        if (auswahl == 0) {
            läuft = false;
            break;
        }

        Kaufergebnis ergebnis;
        if (auswahl < 1 || auswahl > static_cast<int>(snacks.size())) {
            ergebnis = Kaufergebnis::UngueltigeNummer;
        } else {
            Snack& gewählt = snacks[auswahl - 1];

            if (gewählt.bestand <= 0) {
                ergebnis = Kaufergebnis::Ausverkauft;
            } else {
                cout << "Preis für \"" << gewählt.name << "\": "
                          << fixed << setprecision(2)
                          << gewählt.preis << " EUR\n";
                double eingeworfen = eingabeZahlLesen("Bitte Geldbetrag einwerfen (in EUR): ");

                double wechselgeld = 0.0;
                ergebnis = kaufeSnack(gewählt, eingeworfen, gekauft, wechselgeld);

                // --- Ergebnis auswerten ---
                switch (ergebnis) {
                    case Kaufergebnis::Erfolg:
                        cout << fixed << setprecision(2);
                        cout << "  -> \"" << gewählt.name
                                  << "\" wurde ausgegeben.\n";
                        if (wechselgeld > 0.001) {
                            cout << "  -> Ihr Wechselgeld: " << wechselgeld << " EUR\n";
                        }
                        break;

                    case Kaufergebnis::NichtGenugGeld:
                        cout << fixed << setprecision(2);
                        cout << "  -> Nicht genug Geld eingeworfen! Benötigt: "
                                  << gewählt.preis << " EUR, erhalten: "
                                  << eingeworfen << " EUR.\n";
                        cout << "  -> Der eingeworfene Betrag (" << eingeworfen
                                  << " EUR) wird zurückgegeben.\n";
                        break;

                    default:
                        break;
                }
                continue;
            }
        }

        switch (ergebnis) {
            case Kaufergebnis::UngueltigeNummer:
                cout << "  -> Es gibt keinen Snack mit dieser Nummer.\n";
                break;

            case Kaufergebnis::Ausverkauft:
                cout << "  -> Dieser Snack ist leider ausverkauft.\n";
                cout << "  -> Bitte wähle einen anderen Snack.\n";
                break;

            default:
                break;
        }
    }

    
    cout << "\n================ EINKAUFSÜBERSICHT ================\n";
    if (gekauft.empty()) {
        cout << "Es wurden keine Snacks gekauft.\n";
    } else {
        cout << "Du hast folgende Snacks gekauft:\n";

        map<int, int> zusammenfassung;
        for (const auto& typ : gekauft) {
            zusammenfassung[static_cast<int>(typ)]++;
        }

        int nr = 1;
        double gesamtsumme = 0.0;
        for (const auto& eintrag : zusammenfassung) {
            SnackTyp typ = static_cast<SnackTyp>(eintrag.first);
            int      anzahl = eintrag.second;
            double   preis  = snackPreisZuTyp(typ);

            gesamtsumme += preis * anzahl;

            cout << "  " << nr++ << ". " << snackNameZuTyp(typ)
                      << " x" << anzahl << "\n";
        }
        cout << "-------------------------------------------------------\n";
        cout << fixed << setprecision(2);
        cout << "Gesamtausgaben: " << gesamtsumme << " EUR\n";
    }
    cout << "=========================================================\n";
    cout << "Danke für deinen Einkauf.\n";

    return 0;
}

