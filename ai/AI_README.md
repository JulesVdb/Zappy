# Zappy AI — Documentation technique

Client autonome (drone) écrit en **Python**. Il se connecte au serveur en **TCP**,
s'authentifie avec le nom d'une équipe, puis pilote un joueur pour survivre,
collecter des ressources et monter de niveau via les incantations.

## Lancement

```bash
./zappy_ai -p port -n name -h machine
```

| Argument | Description | Défaut |
|---|---|---|
| `-p port` | Port TCP du serveur | requis |
| `-n name` | Nom de l'équipe | requis |
| `-h machine` | Hôte du serveur | `localhost` |

---

## Architecture des modules

```
main.py            — point d'entrée, parsing des arguments
└── Client (client.py)        — socket TCP, handshake, boucle select, file de commandes
    ├── Player (player.py)    — état du drone (niveau, inventaire, vision)
    ├── Brain (brain.py)      — boucle de décision sense / think / act
    ├── protocol.py           — parsing des réponses serveur (MessageType)
    └── navigation.py         — chemins vers une case + recherche de ressource
```

Flux de données :

```
Serveur ──TCP──> Client ──parse──> Player (état)
                   │                  │
                   └──> Brain.tick() ─┘──> commandes ──> Client.send ──> Serveur
```

---

## Modules

### `main.py`
Point d'entrée. Parse `-p / -n / -h`, instancie `Client` et lance `run()`.

---

### `protocol.py`
Transforme les lignes brutes du serveur en messages typés.

| Élément | Description |
|---|---|
| `MessageType` | Enum : `OK`, `KO`, `DEAD`, `LOOK`, `INVENTORY`, `BROADCAST`, `EJECT`, `ELEVATION_UNDERWAY`, `CURRENT_LEVEL`, `CONNECT_NBR`, `WELCOME`, `UNKNOWN` |
| `parse_line(line)` | Identifie le type du message et extrait ses données |
| `LineBuffer` | Accumule les octets reçus et découpe en lignes complètes (`\n`) |

Désambiguïsation `LOOK` / `INVENTORY` : les deux arrivent entre crochets ;
une tuile d'inventaire a la forme `nom nombre` (2e champ numérique), pas une vision.

---

### `navigation.py`
Helpers de déplacement basés sur la numérotation de la vision.

| Fonction | Description |
|---|---|
| `navigate_to_tile(index)` | Retourne la liste de moves (`Forward`/`Left`/`Right`) pour atteindre la tuile `index` de la vision |
| `find_resource(tiles, resource)` | Index de la première tuile (la plus proche) contenant la ressource, sinon `-1` |

La vision est numérotée en triangle qui s'élargit avec le niveau : ligne 0 = case
courante, puis des rangées de plus en plus larges devant le joueur.

---

### `Player` (player.py)
État local du drone, mis à jour depuis les réponses serveur.

| Attribut | Description |
|---|---|
| `team` | Nom de l'équipe |
| `world_width` / `world_height` | Dimensions de la carte |
| `level` | Niveau courant (1–8) |
| `inventory` | Dictionnaire ressource → quantité (`food` initialisé à 10) |
| `last_look` | Dernière vision (liste de tuiles) |

| Méthode | Description |
|---|---|
| `update_inventory(tiles)` | Met à jour l'inventaire depuis une réponse `Inventory` |
| `update_look(tiles)` | Stocke la dernière vision |
| `can_elevate()` | `True` si le niveau a une recette d'élévation |
| `elevation_requirements()` | Prérequis du niveau courant |
| `missing_for_elevation()` | Pierres encore manquantes (dict) |
| `consume_resources(req)` | Prédit la consommation locale lors d'une incantation |

---

### `Client` (client.py)
Connexion réseau et boucle d'événements.

| Constante | Valeur | Rôle |
|---|---|---|
| `MAX_PENDING_COMMANDS` | 10 | Limite de commandes envoyées sans réponse |
| `RECV_SIZE` | 4096 | Taille du buffer de réception |
| `INCANTATION_TIMEOUT_TICKS` | 360 | Watchdog d'incantation bloquée |

| Méthode | Description |
|---|---|
| `connect()` / `handshake()` | Connexion + `WELCOME` → nom d'équipe → slot + dimensions |
| `send_command(cmd)` | Envoie si `pending < 10`, sinon refuse (renvoie `False`) |
| `_handle_message(msg)` | Dispatch des messages serveur (voir table) |
| `_spawn_child()` | Lance un processus enfant (Fork) avec `ZAPPY_GEN` incrémenté |
| `_think()` | Watchdog d'incantation puis `brain.tick()` |
| `run()` | Boucle `select` (timeout 0.05 s) ; s'arrête proprement si le serveur ferme la connexion (réception vide ou erreur d'envoi) |

**Dispatch des messages :**

| Message | Action |
|---|---|
| `DEAD` | Arrête le client |
| `EJECT` | `brain.on_eject(direction)` |
| `BROADCAST` | `brain.on_broadcast(direction, text)` |
| `ELEVATION_UNDERWAY` | Marque l'incantation en cours |
| `CURRENT_LEVEL` | Met à jour le niveau + `brain.on_incantation_success()` |
| `KO` (sur `Incantation`) | `brain.on_incantation_failed()` |
| `LOOK` | `update_look` + `brain.on_look()` |
| `INVENTORY` | `update_inventory` |
| `OK` (sur `Fork`) | `_spawn_child()` |

---

### `Brain` (brain.py)
Cœur décisionnel en boucle **sense → think → act**.

| Méthode | Description |
|---|---|
| `tick(send_fn, pending)` | Un pas : draine la file, gèle en incantation, perçoit, planifie |
| `on_look()` | Marque une vision fraîche disponible |
| `on_incantation_success/failed()` | Réinitialise l'état après une incantation |
| `on_eject(direction)` | Reset file + coordination + force une re-perception |
| `on_broadcast(direction, text)` | Reçoit un appel de ralliement d'un coéquipier |
| `_plan(send_fn)` | Cascade de priorités (voir ci-dessous) |
| `_plan_elevation(...)` | Incante (solo) ou rallie l'équipe (groupe) |
| `_goto_and_take / _wander / _try_fork` | Helpers d'action |

---

## Boucle de décision

```
tick():
  1. file d'actions non vide   → envoyer la prochaine (si pending < 3)
  2. incantation en cours      → gel (rien envoyer)
  3. réponses en attente       → attendre (pending > 0)
  4. pas de vision fraîche     → envoyer Inventory + Look (sense)
  5. vision fraîche            → _plan() (think + act)
```

`_plan()` — cascade de priorités :

```
(a) food sous les pieds & food < 50   → manger jusqu'au buffer
(b) food < 30                         → aller chercher la food visible la plus proche
(c) génération < MAX_GEN & buffer sain → forker un coéquipier (génération bornée)
(d) appel de ralliement reçu         → se déplacer vers l'émetteur
(e) prêt à élever                    → incanter (solo) / beacon (groupe)
(f) en attente sur la case de rdv    → rester (Inventory + Look)
(g) pierres manquantes visibles      → aller les ramasser (+ food au passage)
(h) sinon                            → explorer
```

---

## Protocole parlé (IA → serveur)

`Forward` · `Right` · `Left` · `Look` · `Inventory` · `Take <objet>` ·
`Set <objet>` · `Incantation` · `Fork` · `Broadcast <texte>` · `Eject`

> `Connect_nbr` est reconnu par le parser (`MessageType.CONNECT_NBR`) mais le
> cerveau ne l'émet pas dans la stratégie actuelle.

Réponses interprétées : `ok` / `ko`, `[...]` (Look/Inventory), `message K, txt`
(broadcast), `eject: K`, `Elevation underway`, `Current level: N`, `dead`.

---

## Systèmes clés

### Gestion de la nourriture
- Constantes : `FOOD_CRITICAL=10`, `FOOD_LOW=30`, `FOOD_TARGET=50`, `FOOD_INCANT_MIN=25`
- Le drone **mange toujours** la food présente sous ses pieds jusqu'à `FOOD_TARGET`.
- Sous `FOOD_LOW`, la recherche de food devient prioritaire sur les pierres.
- Une incantation n'est lancée qu'au-dessus de `FOOD_INCANT_MIN`.
- Pendant l'attente (beacon / rdv), l'inventaire est rafraîchi pour ne jamais
  mourir de faim en restant immobile.

### Reproduction (Fork) — bornée par génération
- Variable d'environnement `ZAPPY_GEN` (0 pour le processus racine).
- Chaque nœud forke jusqu'à `FORKS_PER_NODE=2` enfants, jusqu'à `MAX_GEN=2`.
- Population totale bornée à `1 + 2 + 4 = 7` joueurs → **pas de fork bomb**.

### Coordination d'élévation (≥ 2 joueurs)
- Le drone prêt diffuse `ZAPPY:<équipe>:<niveau>` (toutes les `BEACON_BROADCAST`).
- Les coéquipiers du même niveau se déplacent vers l'émetteur (`TOWARD_DIRECTION`),
  budget `FOLLOW_BUDGET`, puis restent sur la case (`RALLY_WAIT`).
- Quand assez de joueurs sont présents : `Set` des pierres puis `Incantation`.

### Éjection
- `Eject` est utilisé **avant une incantation solo** (niveau 1) si un autre joueur
  partage la case, pour l'empêcher de profiter gratuitement.
- À la réception de `eject: K`, le drone vide ses plans et re-perçoit (il a été poussé).

### Table d'incantation
Identique à la spec serveur (voir `server/SERVER_README.md`), définie dans
`ELEVATION_REQUIREMENTS` (player.py).
```
