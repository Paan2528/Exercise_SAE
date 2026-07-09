#include <iostream>   // für Konsolen-Ein-/Ausgabe (cin, cout)
#include <fstream>    // für Dateioperationen (ofstream, ifstream)
#include <string>     // für den Datentyp std::string
#include <limits>     // für std::numeric_limits (zum Leeren des Eingabepuffers)

using namespace std;

int main() {
    string dateiname;
    string inhalt;

    cout << "=== Textdatei-Manager ===" << endl;

    // 3. Der User gibt einen Dateinamen an
    cout << "Wie soll deine Datei heissen? (z.B. notizen.txt): ";
    getline(cin, dateiname);

    // Datei zum Schreiben oeffnen (ofstream = output file stream)
    // Falls die Datei schon existiert, wird sie ueberschrieben.
    ofstream ausgabeDatei(dateiname);

    if (!ausgabeDatei.is_open()) {
        cerr << "Fehler: Die Datei konnte nicht erstellt werden!" << endl;
        return 1;
    }

    // 4. Der User schreibt Text hinein
    cout << "Gib den Text ein, der in die Datei geschrieben werden soll." << endl;
    cout << "(Mit einer leeren Zeile beenden)" << endl;

    string zeile;
    while (true) {
        getline(cin, zeile);
        if (zeile.empty()) {
            break;
        }
        ausgabeDatei << zeile << endl;
    }

    ausgabeDatei.close();
    cout << "\nDatei '" << dateiname << "' wurde erfolgreich gespeichert!\n" << endl;

    // 5. Der User laesst sich die Datei ausgeben
    cout << "Moechtest du den Inhalt der Datei anzeigen lassen? (j/n): ";
    string antwort;
    getline(cin, antwort);

    if (antwort == "j" || antwort == "J" || antwort == "ja" || antwort == "Ja") {
        ifstream eingabeDatei(dateiname); // ifstream = input file stream

        if (!eingabeDatei.is_open()) {
            cerr << "Fehler: Die Datei konnte nicht geoeffnet werden!" << endl;
            return 1;
        }

        cout << "\n--- Inhalt von " << dateiname << " ---" << endl;
        string gelesenZeile;
        while (getline(eingabeDatei, gelesenZeile)) {
            cout << gelesenZeile << endl;
        }
        cout << "--- Ende der Datei ---\n" << endl;

        eingabeDatei.close();
    }

    cout << "Programm beendet." << endl;
    return 0;
}