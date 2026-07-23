# Zappy Server — Documentation technique

## Lancement

```bash
./zappy_server -p port -x width -y height -n name1 name2 ... -c clientsNb -f freq
```

| Argument | Description | Contraintes |
|---|---|---|
| `-p port` | Port TCP | ≥ 1024 |
| `-x width` | Largeur de la carte | 10 – 300 |
| `-y height` | Hauteur de la carte | 10 – 300 |
| `-n name...` | Noms des équipes | ≥ 1 équipe |
| `-c clientsNb` | Slots IA par équipe | ≥ 1 |
| `-f freq` | Fréquence (ticks/s) | 2 – 10000 |

---

## Architecture des classes

```
Server
├── Config            — paramètres de lancement
├── Map               — carte torique 2D de Tile
│   └── Tile          — case avec 7 ressources
├── Protocol          — protocole réseau (envoi/réception)
├── CommandHandler    — logique des commandes IA
├── vector<Client>    — connexions réseau
│   └── PendingCmd    — file de commandes en attente
├── vector<Player>    — joueurs actifs
│   └── Inventory     — inventaire du joueur
└── vector<Egg>       — œufs en attente d'éclosion
```

---

## Classes

### `Config`
Contient tous les paramètres passés en CLI.

| Attribut | Type | Défaut |
|---|---|---|
| `_port` | `unsigned short` | 4242 |
| `_width` / `_height` | `unsigned int` | 10 |
| `_teamNames` | `vector<string>` | — |
| `_clientsNb` | `unsigned int` | 3 |
| `_freq` | `unsigned int` | 100 |

---

### `Resource`
Enum des 7 ressources du jeu.

| Index | Nom | Densité spawn |
|---|---|---|
| 0 | FOOD | 0.5 |
| 1 | LINEMATE | 0.3 |
| 2 | DERAUMERE | 0.15 |
| 3 | SIBUR | 0.1 |
| 4 | MENDIANE | 0.1 |
| 5 | PHIRAS | 0.08 |
| 6 | THYSTAME | 0.05 |

---

### `Tile`
Représente une case de la carte. Stocke un tableau de 7 ressources.

| Méthode | Description |
|---|---|
| `get(Resource)` | Quantité d'une ressource |
| `add(Resource, n)` | Ajoute n unités |
| `remove(Resource, n)` | Retire n unités (retourne `bool`) |

---

### `Map`
Grille 2D torique. Les bords se rejoignent (modulo).

| Méthode | Description |
|---|---|
| `getTile(x, y)` | Retourne la case (wrapping automatique) |
| `wrap(val, max)` | Calcul modulo pour coordonnées |
| `spawnResources()` | Placement initial selon les densités |
| `respawnResources()` | Rééquilibre toutes les 20 ticks |
| `countResource(r)` | Compte le total sur la carte |

---

### `Player`

| Attribut | Description |
|---|---|
| `_id` | ID unique auto-incrémenté |
| `_fd` | File descriptor socket |
| `_x`, `_y` | Position |
| `_orientation` | NORTH=1 EAST=2 SOUTH=3 WEST=4 |
| `_level` | Niveau 1–8 |
| `_teamName` | Équipe |
| `_inventory` | Ressources portées |
| `_foodTicks` | Compteur avant consommation food (init=126) |
| `_frozen` | Bloqué pendant une incantation |

---

### `Egg`

| Attribut | Description |
|---|---|
| `_id` | ID unique |
| `_playerId` | Joueur qui a pondu (-1 = spawn initial) |
| `_x`, `_y` | Position |
| `_teamName` | Équipe |
| `_ticksLeft` | Ticks avant éclosion (init=600, 0=déjà éclos) |
| `_hatched` | `true` si prêt à l'utilisation |

---

### `Client`

| Attribut | Description |
|---|---|
| `_fd` | Socket |
| `_type` | UNKNOWN / GUI / AI |
| `_buf` | Buffer réseau partiel |
| `_cmdQueue` | File de `PendingCmd` (max 10) |

---

### `PendingCmd`

| Attribut | Description |
|---|---|
| `_cmd` | Commande texte |
| `_ticksLeft` | Ticks restants avant exécution |
| `_participants` | IDs joueurs (incantation uniquement) |

---

### `Protocol`
Gère tout le protocole réseau.

| Méthode | Description |
|---|---|
| `sendRaw(fd, msg)` | Envoi brut sur socket |
| `guiBroadcast(msg)` | Envoi à tous les GUI |
| `sendWelcome(fd)` | Envoie `WELCOME\n` |
| `handleHandshake(client, line)` | Identifie GUI ou IA |
| `sendGuiInit(client)` | Dump complet de la carte au GUI |
| `sendAiHandshake(fd)` | Envoie `clientsNb` + dimensions |
| `sendPnw(fd, player)` | `pnw` ciblé sur un seul fd |
| `sendPpo/Plv/Pin(fd, player)` | Position / niveau / inventaire |
| `broadcastPnw/Ppo/Plv/Pdi` | Notifie tous les GUI |
| `broadcastBct(x, y)` | Notifie un changement de case |
| `handleGuiCmd(client, line)` | Traite les requêtes GUI |

---

### `CommandHandler`
Exécute les commandes des IA.

| Méthode publique | Description |
|---|---|
| `handleAiCmd(client, cmd)` | Dispatcher principal |
| `checkIncantation(player)` | Vérifie les prérequis |
| `endIncantation(player, ids)` | Monte en niveau |
| `ticksFor(cmd)` | Durée d'une commande |
| `requirement(level)` | Prérequis par niveau |

**Durées des commandes :**

| Commande | Ticks |
|---|---|
| `Incantation` | 300 |
| `Fork` | 42 |
| `Forward/Right/Left/Look/Broadcast/Take/Set/Eject` | 7 |
| `Inventory` | 1 |
| `Connect_nbr` | 0 |

---

### `Server`
Orchestre la boucle principale avec `poll()`.

| Méthode | Description |
|---|---|
| `run()` | Boucle principale |
| `_initSocket()` | Création/bind du socket |
| `_acceptClient()` | Accepte une connexion |
| `_removeClient(fd)` | Déconnecte et nettoie |
| `_handleData(client)` | Lit et parse les données |
| `_playerSpawn(client, team)` | Crée un joueur sur un œuf |
| `_registerGui(client)` | Initialise un GUI |
| `_tick()` | Un tick du jeu |
| `_tickCommands()` | Traite la file de commandes |
| `_tickPlayers()` | Gestion de la nourriture |
| `_tickEggs()` | Éclosion des œufs |
| `_checkVictory()` | Condition de victoire |
| `_spawnInitialEggs()` | Œufs au démarrage |
| `_playerByFd(fd)` | Retrouve un joueur par son fd |

---

## Boucle principale

```
run()
  _initSocket()       → socket TCP prêt
  _spawnInitialEggs() → clientsNb œufs par équipe (hatched=true)

  while (_running):
    poll(timeout = 1000/freq ms)
    ├── accept()       → _acceptClient()
    ├── recv()         → _handleData()
    └── _tick()
        ├── _tickCommands()    → décrémente, exécute quand ≤ 0
        ├── _tickPlayers()     → food toutes les 126 ticks, mort si 0
        ├── _tickEggs()        → hatched=true après 600 ticks
        ├── respawnResources() → toutes les 20 ticks
        └── _checkVictory()    → seg + _running=false si 6 joueurs nv8
```

---

## Protocole réseau

### Handshake
```
← "WELCOME\n"
→ "GRAPHIC\n"    type=GUI, reçoit dump complet
→ "team1\n"      type=AI, reçoit clientsNb + dimensions
```

### Commandes GUI (client → serveur)

| Requête | Réponse |
|---|---|
| `sgt\n` | `sgt T\n` |
| `sst T\n` | `sst T\n` si `1 ≤ T ≤ 10000`, sinon `sbp\n` |
| `msz\n` | `msz W H\n` |
| `tna\n` | `tna name\n` × N |
| `mct\n` | `bct x y q0..q6\n` × toutes les cases |
| `bct X Y\n` | `bct X Y q0..q6\n` |
| `ppo #n\n` | `ppo #n x y o\n` |
| `plv #n\n` | `plv #n level\n` |
| `pin #n\n` | `pin #n x y q0..q6\n` |
| commande inconnue | `suc\n` |
| mauvais paramètre | `sbp\n` |

### Événements spontanés (serveur → GUI)

| Message | Déclencheur |
|---|---|
| `pnw #n x y o l team\n` | Nouveau joueur |
| `ppo #n x y o\n` | Déplacement |
| `plv #n level\n` | Montée de niveau |
| `pin #n x y q0..q6\n` | Inventaire changé |
| `pdi #n\n` | Mort du joueur |
| `pex #n\n` | Éjection |
| `pbc #n msg\n` | Broadcast |
| `pic x y l #n...\n` | Début incantation |
| `pie x y ok/ko\n` | Fin incantation |
| `pfk #n\n` | Fork lancé |
| `enw #e #p x y\n` | Œuf pondu |
| `ebo #e\n` | Joueur spawné sur œuf |
| `edi #e\n` | Œuf détruit (éjection) |
| `eht #e\n` | Œuf éclos |
| `bct x y q0..q6\n` | Case modifiée |
| `seg team\n` | Victoire |

---

## Table d'incantation

| Niveau | Joueurs | linemate | deraumere | sibur | mendiane | phiras | thystame |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 1→2 | 1 | 1 | 0 | 0 | 0 | 0 | 0 |
| 2→3 | 2 | 1 | 1 | 1 | 0 | 0 | 0 |
| 3→4 | 2 | 2 | 0 | 1 | 0 | 2 | 0 |
| 4→5 | 4 | 1 | 1 | 2 | 0 | 1 | 0 |
| 5→6 | 4 | 1 | 2 | 1 | 3 | 0 | 0 |
| 6→7 | 6 | 1 | 2 | 3 | 0 | 1 | 0 |
| 7→8 | 6 | 2 | 2 | 2 | 2 | 2 | 1 |

---

## Systèmes clés

### Nourriture
- `foodTicks` initialisé à **126** par joueur
- Décrémente chaque tick
- Quand `foodTicks == 0` : `food--`, reset à 126
- Si `food == 0` : `dead\n` envoyé + déconnexion

### Œufs
- `Fork` crée un œuf avec `ticksLeft=600`
- Décrémente chaque tick → `hatched=true` quand `ticksLeft <= 0`
- Spawn initial : œufs créés directement hatchés (`ticksLeft=0`)
- Connexion IA : spawn sur le premier œuf éclos de son équipe

### Victoire
6 joueurs d'une même équipe au niveau 8 → `seg teamName\n` à tous les GUI → `_running = false`
