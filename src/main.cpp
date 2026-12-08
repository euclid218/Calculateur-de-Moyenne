#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <string_view>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

struct Matiere {
    std::string nom;
    double moyenne = 0.0;
    double coeff = 1.0;
    bool renseignee = false;
};

namespace {

void activerUtf8() noexcept {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

void vider() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string nettoyer(std::string_view s) {
    std::string out;
    out.reserve(s.size());
    for (unsigned char c : s) {
        if (c != ' ' && c != '-' && c != '\'') {
            out.push_back(static_cast<char>(std::tolower(c)));
        }
    }
    return out;
}

std::string_view normaliserClasse(std::string_view s) {
    const std::string k = nettoyer(s);
    if (k == "6" || k == "6e" || k == "6eme" || k == "6ème") return "6eme";
    if (k == "5" || k == "5e" || k == "5eme" || k == "5ème") return "5eme";
    if (k == "4" || k == "4e" || k == "4eme" || k == "4ème") return "4eme";
    if (k == "3" || k == "3e" || k == "3eme" || k == "3ème") return "3eme";
    if (k == "2" || k == "2nd" || k == "2nde" || k == "seconde") return "Seconde";
    if (k == "1" || k == "1ere" || k == "1ère" || k == "premiere" || k == "première") return "Premiere";
    if (k == "t" || k == "tle" || k == "term" || k == "terminale") return "Terminale";
    return {};
}

std::string lireTexte(std::string_view prompt) {
    std::string s;
    while (s.empty()) {
        std::cout << prompt;
        if (std::getline(std::cin >> std::ws, s) && !s.empty()) {
            return s;
        }
        vider();
    }
    return s;
}

int lireChoix(std::string_view prompt, int minV, int maxV) {
    int v = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> v && v >= minV && v <= maxV) {
            vider();
            return v;
        }
        std::cout << "Choix invalide.\n";
        vider();
    }
}

double lireDouble(std::string_view prompt, double minV, double maxV, bool strictMin = false) {
    double v = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> v) {
            const bool okMin = strictMin ? (v > minV) : (v >= minV);
            if (okMin && v <= maxV) {
                vider();
                return v;
            }
        }
        std::cout << "Valeur invalide.\n";
        vider();
    }
}

int menu(std::string_view titre, const std::vector<std::string_view>& items, bool zeroFin = false) {
    std::cout << "\n--- " << titre << " ---\n";
    for (std::size_t i = 0; i < items.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << items[i] << '\n';
    }
    if (zeroFin) std::cout << "  0. Terminer\n";
    return lireChoix("Choix : ", zeroFin ? 0 : 1, static_cast<int>(items.size()));
}

std::string choisirLV2() {
    const std::vector<std::string_view> lv2 = {"Espagnol", "Italien", "Allemand", "Arabe", "Autre"};
    const int c = menu("LV2", lv2, false);
    if (c < 5) return "LV2 " + std::string(lv2[static_cast<std::size_t>(c - 1)]);
    return "LV2 " + lireTexte("Nom de la LV2 : ");
}

void ajouterSpecs(std::vector<Matiere>& liste, int nb, double coeff) {
    const std::vector<std::string_view> specs = {
        "Maths (Spe)", "Physique-Chimie (Spe)", "SVT (Spe)",
        "Sciences de l'Ingenieur (Spe)", "NSI (Spe)", "SES (Spe)",
        "HGGSP (Spe)", "HLP (Spe)", "LLCE (Spe)", "Arts (Spe)"
    };
    for (int i = 1; i <= nb; ++i) {
        const int idx = menu("Specialite #" + std::to_string(i), specs, false);
        liste.push_back(Matiere{std::string(specs[static_cast<std::size_t>(idx - 1)]), 0.0, coeff, false});
    }
}

void ajouterOptions(std::vector<Matiere>& liste, std::string_view classe) {
    if (lireChoix("\nAjouter des options (1=Oui, 0=Non) ? ", 0, 1) == 0) return;

    const std::vector<std::string_view> opts = {
        "Option Espagnol (LV3)", "Option Italien (LV3)",
        "Option Sciences de l'Ingenieur", "Option CIT",
        "Option Latin", "Option Grec", "Option Section Euro",
        "Option Maths Comp / Expertes", "Option Arts / Musique / Theatre",
        "Option EPS", "Autre option"
    };

    while (true) {
        const int idx = menu("Options (" + std::string(classe) + ")", opts, true);
        if (idx == 0) break;
        std::string nom = (idx == static_cast<int>(opts.size()))
            ? lireTexte("Nom de l'option : ")
            : std::string(opts[static_cast<std::size_t>(idx - 1)]);
        const double coeff = lireDouble("Coeff de l'option : ", 0.0, 100.0, true);
        liste.push_back(Matiere{std::move(nom), 0.0, coeff, false});
    }
}

std::vector<Matiere> creerMatieres(std::string_view classe) {
    std::vector<Matiere> m;
    m.reserve(16);

    auto ajouterListe = [&](const std::vector<std::string_view>& noms, double coeff = 1.0) {
        for (std::string_view n : noms) {
            m.push_back(Matiere{std::string(n), 0.0, coeff, false});
        }
    };

    if (classe == "6eme") {
        ajouterListe({"Francais", "Maths", "LV1 Anglais", "Histoire-Geo-EMC", "SVT", "Physique-Chimie", "Arts Plastiques", "Musique", "EPS"});
    } else if (classe == "5eme" || classe == "4eme" || classe == "3eme") {
        ajouterListe({"Francais", "Maths", "LV1 Anglais"});
        m.push_back(Matiere{choisirLV2(), 0.0, 1.0, false});
        ajouterListe({"Histoire-Geo-EMC", "SVT", "Physique-Chimie", "Technologie", "Arts Plastiques", "Musique", "EPS"});
    } else if (classe == "Seconde") {
        ajouterListe({"Francais", "Maths", "LV1 Anglais"});
        m.push_back(Matiere{choisirLV2(), 0.0, 1.0, false});
        ajouterListe({"Histoire-Geo", "Physique-Chimie", "SVT", "SES", "SNT", "EPS"});
        ajouterListe({"EMC"}, 0.5);
    } else {
        m.push_back(Matiere{classe == "Premiere" ? "Francais" : "Philosophie", 0.0, 1.0, false});
        ajouterListe({"LV1 Anglais"});
        m.push_back(Matiere{choisirLV2(), 0.0, 1.0, false});
        ajouterListe({"Histoire-Geo", "Ens. Scientifique", "EPS"});
        ajouterListe({"EMC"}, 0.5);
        ajouterSpecs(m, classe == "Premiere" ? 3 : 2, 2.0);
    }

    ajouterOptions(m, classe);
    return m;
}

} // namespace

int main() {
    activerUtf8();

    std::string_view classe;
    while (classe.empty()) {
        classe = normaliserClasse(lireTexte("Classe (6eme -> Terminale) : "));
        if (classe.empty()) std::cout << "Classe invalide.\n";
    }

    std::vector<Matiere> matieres = creerMatieres(classe);

    std::cout << "\nEntre directement la moyenne de chaque matiere (-1 pour ignorer)\n";
    for (Matiere& m : matieres) {
        const double moy = lireDouble(m.nom + " (/20) : ", -1.0, 20.0, false);
        if (moy >= 0.0) {
            m.moyenne = moy;
            m.renseignee = true;
        }
    }

    double sommePond = 0.0;
    double sommeCoeff = 0.0;

    std::cout << "\n--- Recap (" << classe << ") ---\n" << std::fixed << std::setprecision(2);
    for (const Matiere& m : matieres) {
        if (m.renseignee) {
            std::cout << m.nom << " : " << m.moyenne << " / 20 (coeff " << m.coeff << ")\n";
            sommePond += m.moyenne * m.coeff;
            sommeCoeff += m.coeff;
        } else {
            std::cout << m.nom << " : -\n";
        }
    }

    std::cout << "-----------------------------\n";
    if (sommeCoeff > 0.0) {
        std::cout << "Moyenne generale : " << (sommePond / sommeCoeff) << " / 20\n";
    } else {
        std::cout << "Aucune moyenne saisie.\n";
    }

    return 0;
}