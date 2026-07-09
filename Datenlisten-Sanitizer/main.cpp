#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Car {
    string brand;
    string model;
    string category;   
    int year;
    vector<string> tags;   
    string description;
};

string toLower(const string& text) {
    string result = text;
    transform(result.begin(), result.end(), result.begin(),
                    [](unsigned char c) { return tolower(c); });
    return result;
}

bool matchesKeyword(const Car& car, const string& keyword) {
    const string needle = toLower(keyword);

    auto contains = [&](const string& haystack) {
        return toLower(haystack).find(needle) != string::npos;
    };

    if (contains(car.brand) || contains(car.model) ||
        contains(car.category) || contains(car.description)) {
        return true;
    }

    return any_of(car.tags.begin(), car.tags.end(),
                        [&](const string& tag) { return contains(tag); });
}


vector<Car> createCarList() {
    return {
        {"Porsche", "911 GT3", "Sportwagen", 2022,
         {"Heckmotor", "Saugmotor", "Rennstrecke"},
         "Ein puristischer Sportwagen mit Saugmotor, der für seine "
         "praezise Fahrdynamik auf der Rennstrecke bekannt ist."},

        {"Volkswagen", "Golf GTI", "Kompaktklasse", 2023,
         {"Turbo", "Alltagstauglich", "Hot Hatch"},
         "Der Klassiker unter den Hot Hatches, kombiniert Alltagstauglichkeit "
         "mit spürbarem Fahrspass."},

        {"Tesla", "Model 3", "Limousine", 2021,
         {"Elektro", "Autopilot", "Reichweite"},
         "Eine vollelektrische Limousine mit langer Reichweite und "
         "umfangreichen Assistenzsystemen."},

        {"Jeep", "Wrangler", "SUV", 2020,
         {"Gelaende", "Allrad", "Cabrio"},
         "Ein robustes Geländefahrzeug mit permanentem Allradantrieb "
         "und abnehmbarem Dach fuer den Offroad-Einsatz."},

        {"BMW", "M3", "Limousine", 2023,
         {"Turbo", "Allrad", "Rennstrecke"},
         "Eine sportliche Limousine mit Turbomotor, die sich sowohl "
         "im Alltag als auch auf der Rennstrecke wohlfühlt."}
    };
}

vector<Car> searchCars(const vector<Car>& cars,
                         const string& keyword) {
    vector<Car> result;
    copy_if(cars.begin(), cars.end(), back_inserter(result),
                  [&](const Car& car) { return matchesKeyword(car, keyword); });
    return result;
}

void printCars(const vector<Car>& cars) {
    if (cars.empty()) {
        cout << "Keine Ergebnisse gefunden.\n";
        return;
    }

    for (const auto& car : cars) {
        cout << "-----------------------------\n";
        cout << "Marke:        " << car.brand << "\n";
        cout << "Modell:       " << car.model << "\n";
        cout << "Kategorie:    " << car.category << "\n";
        cout << "Baujahr:      " << car.year << "\n";

        cout << "Tags:         ";
        for (size_t i = 0; i < car.tags.size(); ++i) {
            cout << car.tags[i];
            if (i + 1 < car.tags.size()) cout << ", ";
        }
        cout << "\n";

        cout << "Beschreibung: " << car.description << "\n";
    }
    cout << "-----------------------------\n";
}


// main – interaktive Suchschleife
// ------------------------------------------------------------
int main() {
    const std::vector<Car> cars = createCarList();

    cout << "=== Autodatenbank ===\n";
    cout << "Insgesamt " << cars.size() << " Autos geladen.\n\n";
    cout << "Gib ein Suchwort ein (z.B. eine Marke, ein Modell, eine\n";
    cout << "Kategorie oder ein Schlagwort wie \"Allrad\" oder \"Elektro\").\n";
    cout << "Mit \"exit\" beendest du das Programm.\n\n";

    string input;
    while (true) {
        cout << "Suchbegriff: ";
        if (!getline(cin, input)) {
            break; 
        }

        while (!input.empty() && isspace(static_cast<unsigned char>(input.front())))
            input.erase(input.begin());
        while (!input.empty() && std::isspace(static_cast<unsigned char>(input.back())))
            input.pop_back();

        if (input == "exit") {
            cout << "Programm wird beendet.\n";
            break;
        }

        if (input.empty()) {
            cout << "Bitte gib einen Suchbegriff ein.\n\n";
            continue;
        }

        vector<Car> results = searchCars(cars, input);
        cout << "\n" << results.size() << " Treffer für \"" << input << "\":\n";
        printCars(results);
        cout << "\n";
    }

    return 0;
}
