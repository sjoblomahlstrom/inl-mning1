#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <limits>

using namespace std;


vector<double> matvarden;


void rensaInmatning() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void laggTillVarden() {
    cout << "\nAnge mätvärden (skriv 'q' för att avsluta):\n";
    string input;
    while (true) {
        cout << "Mätvärde: ";
        cin >> input;
        if (input == "q" || input == "Q") break;
        try {
            double varde = stod(input);
            matvarden.push_back(varde);
        }
        catch (...) {
            cout << "Fel: Ogiltigt tal. Försök igen.\n";
        }
    }
}


void visaStatistik() {
    if (matvarden.empty()) {
        cout << "\nDet finns inga mätvärden.\n";
        return;
    }

    int antal = matvarden.size();
    double summa = 0, minV = matvarden[0], maxV = matvarden[0];

    for (double v : matvarden) {
        summa += v;
        if (v < minV) minV = v;
        if (v > maxV) maxV = v;
    }

    double medel = summa / antal;
    double varians = 0;

    for (double v : matvarden) {
        varians += pow(v - medel, 2);
    }

    varians = (antal > 1) ? varians / (antal - 1) : 0;
    double stdAvvikelse = sqrt(varians);

    cout << "\n--- Statistik ---\n";
    cout << "Antal värden: " << antal << "\n";
    cout << "Summa: " << summa << "\n";
    cout << "Medelvärde: " << medel << "\n";
    cout << "Minsta värde: " << minV << "\n";
    cout << "Största värde: " << maxV << "\n";
    cout << "Varians: " << varians << "\n";
    cout << "Standardavvikelse: " << stdAvvikelse << "\n";
    cout << "------------------\n";
}

// Sök efter ett visst värde
void sokVarde() {
    if (matvarden.empty()) {
        cout << "\nListan är tom.\n";
        return;
    }

    double sok;
    cout << "Ange värdet du vill söka efter: ";
    cin >> sok;

    if (cin.fail()) {
        cout << "Fel: Du måste ange ett tal.\n";
        rensaInmatning();
        return;
    }

    auto it = find(matvarden.begin(), matvarden.end(), sok);
    if (it != matvarden.end()) {
        cout << "Värdet " << sok << " finns i listan.\n";
    }
    else {
        cout << "Värdet " << sok << " finns inte i listan.\n";
    }
}

// Sortera listan
void sorteraLista() {
    if (matvarden.empty()) {
        cout << "\nListan är tom.\n";
        return;
    }

    char val;
    cout << "Vill du sortera stigande (s) eller fallande (f)? ";
    cin >> val;

    if (val == 's' || val == 'S') {
        sort(matvarden.begin(), matvarden.end());
    }
    else if (val == 'f' || val == 'F') {
        sort(matvarden.begin(), matvarden.end(), greater<double>());
    }
    else {
        cout << "Fel: Ogiltigt val.\n";
        return;
    }

    cout << "Sorterad lista:\n";
    for (double v : matvarden) {
        cout << v << " ";
    }
    cout << "\n";
}

// Visa meny
void visaMeny() {
    cout << "\n--- Mätvärdesprogram ---\n";
    cout << "1. Lägg till nya mätvärden\n";
    cout << "2. Visa statistiken\n";
    cout << "3. Söka efter ett visst värde\n";
    cout << "4. Sortera listan av mätvärden\n";
    cout << "5. Avsluta programmet\n";
    cout << "Välj ett alternativ (1-5): ";
}

// Huvudprogram
int main() {
    int val;

    do {
        visaMeny();
        cin >> val;

        if (cin.fail()) {
            cout << "Fel: Ogiltigt menyval.\n";
            rensaInmatning();
            continue;
        }

        switch (val) {
        case 1: laggTillVarden(); break;
        case 2: visaStatistik(); break;
        case 3: sokVarde(); break;
        case 4: sorteraLista(); break;
        case 5: cout << "Programmet avslutas.\n"; break;
        default: cout << "Fel: Välj mellan 1 och 5.\n";
        }

    } while (val != 5);

    return 0;
}
