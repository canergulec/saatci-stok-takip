#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

struct Saat {
    int id;
    string marka;
    string model;
    int stok;
    double fiyat;
};

vector<Saat> envanter;
int sonrakiId = 1;

void saatEkle() {
    Saat s;
    s.id = sonrakiId++;

    cout << "\n--- YENI SAAT EKLE ---\n";
    cin.ignore();
    cout << "Marka: ";
    getline(cin, s.marka);
    cout << "Model: ";
    getline(cin, s.model);
    cout << "Stok Adedi: ";
    cin >> s.stok;
    cout << "Fiyat (TL): ";
    cin >> s.fiyat;

    envanter.push_back(s);
    cout << "\n[Basarili] Saat envantere eklendi! (ID: " << s.id << ")\n";
}

void saatListele() {
    cout << "\n--- SAAT ENVANTER LISTESI ---\n";
    if (envanter.empty()) {
        cout << "Envanterde kayitli saat bulunmamaktadir.\n";
        return;
    }

    cout << left << setw(6) << "ID"
         << setw(16) << "Marka"
         << setw(20) << "Model"
         << setw(10) << "Stok"
         << setw(12) << "Fiyat (TL)" << "\n";
    cout << string(64, '-') << "\n";

    for (const auto& s : envanter) {
        cout << left << setw(6) << s.id
             << setw(16) << s.marka
             << setw(20) << s.model
             << setw(10) << s.stok
             << fixed << setprecision(2) << s.fiyat << "\n";
    }
}

void saatAra() {
    cout << "\n--- SAAT ARA ---\n";
    if (envanter.empty()) {
        cout << "Arama yapilacak kayit bulunmamaktadir.\n";
        return;
    }

    string aranan;
    cin.ignore();
    cout << "Aranacak Marka veya Model: ";
    getline(cin, aranan);

    bool bulundu = false;
    cout << "\nArama Sonuclari:\n";
    for (const auto& s : envanter) {
        if (s.marka.find(aranan) != string::npos || s.model.find(aranan) != string::npos) {
            cout << "ID: " << s.id
                 << " | Marka: " << s.marka
                 << " | Model: " << s.model
                 << " | Stok: " << s.stok
                 << " | Fiyat: " << fixed << setprecision(2) << s.fiyat << " TL\n";
            bulundu = true;
        }
    }

    if (!bulundu) {
        cout << "Aranan kritere uygun saat bulunamadi.\n";
    }
}

void saatSil() {
    cout << "\n--- SAAT SIL ---\n";
    if (envanter.empty()) {
        cout << "Silinecek kayit bulunmamaktadir.\n";
        return;
    }

    int silId;
    cout << "Silmek istediginiz saatin ID numarasi: ";
    cin >> silId;

    for (auto it = envanter.begin(); it != envanter.end(); ++it) {
        if (it->id == silId) {
            cout << "[Basarili] " << it->marka << " " << it->model << " silindi.\n";
            envanter.erase(it);
            return;
        }
    }

    cout << "Belirtilen ID numarasi ile eslesen kayit bulunamadi.\n";
}

int main() {
    int secim;

    do {
        cout << "\n====================================\n";
        cout << "   SAATCI STOK TAKIP OTOMASYONU\n";
        cout << "====================================\n";
        cout << "1. Yeni Saat Ekle\n";
        cout << "2. Saatleri Listele\n";
        cout << "3. Saat Ara\n";
        cout << "4. Saat Sil\n";
        cout << "0. Cikis\n";
        cout << "------------------------------------\n";
        cout << "Seciminiz: ";
        cin >> secim;

        switch (secim) {
            case 1: saatEkle(); break;
            case 2: saatListele(); break;
            case 3: saatAra(); break;
            case 4: saatSil(); break;
            case 0: cout << "\nProgramdan cikiliyor...\n"; break;
            default: cout << "\nGecersiz secim! Lutfen tekrar deneyin.\n";
        }
    } while (secim != 0);

    return 0;
}
