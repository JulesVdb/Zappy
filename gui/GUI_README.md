# Zappy GUI — Documentation technique

Client graphique **observateur** écrit en **C++17 / SFML**. Il se connecte au
serveur en **TCP** et s'authentifie avec la commande `GRAPHIC`, puis affiche le
monde en temps réel.

## Lancement

```bash
./zappy_gui -p port -h machine
```

| Argument | Description | Défaut |
|---|---|---|
| `-p port` | Port TCP du serveur | requis |
| `-h machine` | Hôte du serveur | `localhost` |

> À lancer **depuis la racine du dépôt** : les assets (icônes, police) sont
> référencés en chemins relatifs `gui/assets/...`. La police est embarquée
> (`gui/assets/font.ttf`) pour rester portable (Linux / macOS).

---

## Architecture des classes

```
Serveur ──TCP──> Network ──> Parser ──> GameState ──> Views ──> fenêtre SFML
```

```
main (gameLoop)
├── Args                 — arguments CLI (-p, -h)
├── Network              — socket TCP, handshake GRAPHIC, recv/send
├── Parser               — parse le protocole, remplit le GameState
├── GameState            — état du monde
│   ├── Tile             — ressources d'une case
│   ├── Player           — joueur (position, niveau, inventaire)
│   ├── Egg              — œuf
│   ├── Broadcast        — message diffusé
│   ├── Incantation      — incantation en cours
│   └── Hatching / Expulsion / DyingPlayer — effets temporaires
├── Camera               — vue, zoom, redimensionnement, contrôles
├── Console / CommandValidator / ConsoleCommandHandler — saisie terminal
├── Layout               — dimensions panneau/map + chemins d'assets
├── ItemTextures         — chargement + cache des textures
└── Views                — une classe par élément à dessiner
```

Toutes les données sont **encapsulées en classes** (membres privés + accesseurs) :
aucun `struct` POD, aucune fonction libre (hormis `main`).

---

## Classes

### `Args`
Arguments de la ligne de commande.

| Méthode | Description |
|---|---|
| `Args::parse(argc, argv)` | Parse `-p` / `-h`, retourne `optional<Args>` |
| `Args::usage(bin)` | Affiche l'aide |
| `host()` / `port()` | Accesseurs |

---

### `Layout`
Dimensions de l'interface et chemins des ressources (tout en `static`).

| Membre | Description |
|---|---|
| `sidePanelWidth(w)` | Largeur du panneau latéral (bornée) |
| `panelX(w)` | Abscisse de début du panneau |
| `mapWidth(w)` | Largeur réservée à la carte |
| `FONT_PATH`, `*_PATH` | Chemins de la police et des icônes |

---

### `ItemTextures`
Chargement paresseux et **cache** des textures d'items (méthodes statiques).

| Méthode | Description |
|---|---|
| `heal()` `potion()` `sword()` … `egg()` | Retourne la texture (chargée une fois, mise en cache) |

---

### `Tile`
Ressources d'une case (tableau privé de 7 entiers).

| Méthode | Description |
|---|---|
| `get(i)` | Quantité de la ressource `i` (0–6) |
| `set(i, v)` / `add(i, v)` | Fixe / incrémente |

---

### `Player`

| Méthode | Description |
|---|---|
| `id()` / `setId()` | Identifiant |
| `x()` `y()` / `setPos()` | Position |
| `orientation()` / `setOrientation()` | 1=N 2=E 3=S 4=O |
| `level()` / `setLevel()` | Niveau |
| `team()` / `setTeam()` | Équipe |
| `inventory()` / `setInventory()` | Inventaire (7 entiers) |

---

### `Egg`

| Méthode | Description |
|---|---|
| `id()` / `playerId()` | Identifiants |
| `x()` / `y()` | Position |
| `ready()` / `setReady()` | Éclos (prêt à accueillir un joueur) |

---

### `Broadcast` / `Incantation`

| Classe | Accesseurs |
|---|---|
| `Broadcast` | `playerId()`, `text()` |
| `Incantation` | `x()`, `y()`, `level()` |

---

### `Hatching` / `Expulsion` / `DyingPlayer`
Effets temporaires animés ; `decTime(dt)` décrémente leur durée de vie.

| Classe | Accesseurs |
|---|---|
| `Hatching` | `x()`, `y()`, `timeLeft()`, `decTime()` |
| `Expulsion` | `x()`, `y()`, `timeLeft()`, `decTime()` |
| `DyingPlayer` | `player()`, `timeLeft()`, `decTime()` |

---

### `GameState`
État global du monde. Conteneurs exposés par **accesseurs** (const + non-const).

| Accesseur | Contenu |
|---|---|
| `width()` `height()` `timeUnit()` `winner()` | Dimensions, fréquence, gagnant |
| `map()` | Grille 2D de `Tile` |
| `players()` / `eggs()` | `map<int, Player>` / `map<int, Egg>` |
| `dyingPlayers()` | Joueurs en animation de mort |
| `broadcasts()` `incantations()` `hatchings()` `expulsions()` | Effets en cours |
| `serverMessages()` `awaitingPrints()` | Messages serveur / requêtes en attente |
| `selectedTile()` | Case sélectionnée (popup) |

---

### `Network`
Connexion et échanges TCP (possède le socket).

| Méthode | Description |
|---|---|
| `connect(args)` | Connexion au serveur |
| `handshake()` | Reçoit `WELCOME`, envoie `GRAPHIC` |
| `poll(parser, state)` | Lit les données et les passe au parser |
| `send(cmd)` | Envoie une requête au serveur |

---

### `Parser`
Interprète les messages du protocole et remplit le `GameState`.

| Méthode | Description |
|---|---|
| `feed(data, state)` | Découpe en lignes et dispatche chaque commande |
| `parse<Cmd>(...)` (privées) | Une méthode par commande du protocole |

---

### `Camera`
Vue du monde et entrées utilisateur.

| Méthode | Description |
|---|---|
| `handleInput(dt)` | Déplacement clavier (ZQSD) |
| `applyTo()` / `resetTo()` | Bascule vue monde / vue UI |
| `onResize()` `onKeyPressed()` … | Événements fenêtre |
| `mapPixelToWorld()` | Conversion pixel → monde (clic case) |
| `drawControls()` / `drawResetButton()` | Aide + bouton reset |

---

### `Console` / `CommandValidator` / `ConsoleCommandHandler`
Saisie de commandes dans le terminal.

| Classe | Rôle |
|---|---|
| `Console` | Lecture **non bloquante** des lignes du terminal (`poll()`) |
| `CommandValidator` | `isValid(cmd)` : refuse les commandes inconnues / mal formées |
| `ConsoleCommandHandler` | `handle(...)` : valide puis envoie au serveur |

---

### Vues

| Classe | Rôle |
|---|---|
| `Map` | carte 2D + ressources des cases |
| `PlayerRenderer` | joueurs (position, orientation, niveau, couleur d'équipe, badges) |
| `Eggs` | œufs + animation d'éclosion |
| `Team` | panneau équipes + inventaire cumulé |
| `MapInfo` | infos générales (taille, joueurs, œufs, équipes) |
| `Legend` | légende des ressources + totaux |
| `InventoryView` | rendu d'un inventaire en icônes |
| `SidePanel` | panneau latéral à sections repliables |
| `TileInfo` | popup d'info au clic sur une case |
| `Timer` / `Frequency` | temps écoulé / fréquence |
| `MessagesView` | broadcasts des joueurs + messages serveur |
| `IncantationView` | cercle d'incantation animé |
| `ExpulsionView` | onde de choc d'expulsion |
| `Death` | animation de mort d'un joueur (croix rouge) |

---

## Boucle principale

```
gameLoop()
  while (window ouverte):
    ├── événements SFML   → Camera (clavier, resize) + clic (case / panneau / reset)
    ├── Console.poll()    → ConsoleCommandHandler.handle() → Network.send()
    ├── Network.poll()    → Parser.feed() → met à jour le GameState
    ├── update des effets → Death / Eggs / Expulsion (decTime)
    └── rendu             → Views (carte, joueurs, effets, panneau, messages)
```

---

## Protocole réseau

### Handshake
```
←  "WELCOME\n"
→  "GRAPHIC\n"
←  msz, tna, sgt, bct…   (dump initial du monde)
```

### Messages parsés (serveur → GUI)
```
msz  bct  tna  pnw  ppo  plv  pin  pex  pbc  pic  pie  pfk
pdr  pgt  pdi  enw  ebo  edi  sgt  sst  seg  smg
```

### Requêtes envoyables (GUI → serveur)

| Commande | Effet |
|---|---|
| `sst T` | change la fréquence du jeu (`T` entre 2 et 10000) |
| `sgt` | demande la fréquence actuelle |
| `ppo #n` / `plv #n` / `pin #n` | position / niveau / inventaire d'un joueur |

---

## Contrôles

| Action | Entrée |
|---|---|
| Déplacer la caméra | `Z` / `Q` / `S` / `D` |
| Zoom avant / arrière | flèches `Haut` / `Bas` |
| Réinitialiser la caméra | bouton « Reset camera » |
| Sélectionner une case (popup) | clic gauche sur la map |
| Replier / déplier un panneau | clic sur l'en-tête `[-]` / `[+]` |
| Envoyer une commande | la taper dans le terminal du GUI |

---

## Systèmes clés

- **Police embarquée** : `gui/assets/font.ttf` (chemin relatif, portable).
- **Animations fluidifiées** (*ease-out*) : éclosion d'œuf et onde d'expulsion ;
  pulsation d'incantation, croix de mort.
- **Mises à jour temps réel** des ressources par case (`pgt` / `pdr`) et des
  inventaires (`pin`).
- **Écran de victoire** : à la réception de `seg <équipe>` (6 joueurs au niveau 8),
  un overlay « <équipe> wins! » s'affiche.
