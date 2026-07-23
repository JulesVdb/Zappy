# Zappy

Jeu réseau où plusieurs équipes s'affrontent sur une carte torique remplie de
ressources. **La première équipe à élever 6 joueurs au niveau maximum (8) gagne.**

Le projet est composé de **trois binaires** indépendants qui communiquent en TCP :

| Binaire | Rôle | Langage |
|---|---|---|
| `zappy_server` | Génère et arbitre le monde, applique les règles | C++ |
| `zappy_gui` | Visualise le monde en temps réel (observateur) | C++ / SFML |
| `zappy_ai` | Pilote un drone (joueur) de façon autonome | Python |

```
                 ┌──────────────┐
        TCP      │  zappy_server│      TCP
   ┌────────────▶│  (le monde)  │◀────────────┐
   │             └──────────────┘             │
   │                    ▲                     │
   │ "GRAPHIC"          │ "team1", "team2"... │
┌──┴────────┐           │                  ┌──┴───────┐
│ zappy_gui │           └──────────────────│ zappy_ai │ × N (un par drone)
│ (observe) │                              │ (joue)   │
└───────────┘                              └──────────┘
```

---

## Prérequis

| Composant | Dépendances |
|---|---|
| `zappy_server` | `g++` (C++17), `make` |
| `zappy_gui` | `g++` (C++17), `make`, **SFML** (graphics, window, network, system) |
| `zappy_ai` | **Python ≥ 3.9** (annotations `list[str]`) |

---

## Compilation

À la racine du projet :

```bash
make          # compile server + gui + ai
make clean    # supprime les objets
make fclean   # supprime objets + binaires
make re       # reconstruit tout
```

Chaque composant possède aussi son propre `Makefile` (`server/`, `gui/`, `ai/`).

---

## Lancement

```bash
# 1. Le serveur
./zappy_server -p 4242 -x 20 -y 20 -n team1 team2 -c 6 -f 100

# 2. Le client graphique (observateur)
./zappy_gui -p 4242 -h localhost

# 3. Un ou plusieurs drones IA
./zappy_ai -p 4242 -n team1 -h localhost
```

Le serveur doit être lancé en premier. Le GUI s'authentifie avec le mot-clé
réservé `GRAPHIC` ; chaque IA s'authentifie avec un nom d'équipe.

---

## Règles du jeu (résumé)

- **Le monde** est une carte torique (les bords se rejoignent) parsemée de
  nourriture et de 6 pierres : *linemate, deraumere, sibur, mendiane, phiras, thystame*.
- **La nourriture** est vitale : 1 unité = 126 unités de temps de vie. Un drone
  sans nourriture meurt.
- **L'élévation (incantation)** fait monter de niveau : il faut réunir sur une
  même case un certain nombre de pierres **et** de joueurs de même niveau
  (voir la table dans `server/SERVER_README.md`).
- **La vision** s'élargit à chaque niveau ; le **son** (broadcast) se propage avec
  une direction relative à l'orientation du récepteur.
- **Le temps** : une action dure `action / f` secondes, où `f` est la fréquence
  passée au serveur (`-f`).
- **Victoire** : 6 joueurs d'une équipe au niveau 8.

---

## Communication

| Lien | Authentification | Sens |
|---|---|---|
| IA ↔ serveur | nom d'équipe | commandes du drone ↔ réponses |
| GUI ↔ serveur | `GRAPHIC` | requêtes d'info ↔ flux d'événements |

- Une IA peut envoyer jusqu'à **10 commandes** d'avance sans réponse.
- Le serveur tourne en **un seul thread** et multiplexe avec `poll()`.

---

## Documentation détaillée

| Composant | Documentation |
|---|---|
| Serveur | [`server/SERVER_README.md`](server/SERVER_README.md) |
| Client graphique | [`gui/GUI_README.md`](gui/GUI_README.md) |
| Intelligence artificielle | [`ai/AI_README.md`](ai/AI_README.md) |

---

## Arborescence

```
.
├── Makefile              — build global (server + gui + ai)
├── README.md            — ce fichier
├── server/              — zappy_server (C++)
│   ├── include/  src/
│   └── SERVER_README.md
├── gui/                 — zappy_gui (C++ / SFML)
│   ├── include/  src/
│   └── GUI_README.md
└── ai/                  — zappy_ai (Python)
    ├── src/
    └── AI_README.md
```
