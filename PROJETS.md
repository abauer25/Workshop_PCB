# Projets possibles pour le workshop

Sélection de 10 circuits à présenter au comité de Robopoly pour le PCB du workshop. Aucun choix n'est fait pour l'instant.

Rappel des contraintes (voir `CLAUDE.md`) :
* PCB figé et précommandé, que les participants recréent dans KiCad au jour 1 (routage faisable par un débutant en environ 2h30).
* Soudure au jour 2 par des débutants : composants traversants (THT) et **gros CMS** acceptés.
* Boîtier dessiné dans Fusion au jour 2, imprimé sur les 6 imprimantes du local pendant la nuit, tous dans la même couleur : PCB petit.
* Pas de firmware à écrire par les participants : si microcontrôleur, il est programmé à l'avance.

## Composants acceptés pour la soudure

* **OK pour débutants** : traversants ; résistances, condensateurs et LED en **1206** (ou plus gros, 1210 si besoin), avec empreintes KiCad « HandSolder » ; boîtiers SOIC (pas de 1,27 mm) et SOT23 ; LED WS2812B en boîtier 5050 ; boutons CMS 6 × 6 mm ; condensateurs électrolytiques.
* **À éviter ou à faire préassembler** : 0805 et plus petit, QFN, pas de 0,5 mm (connecteur USB C 16 broches par exemple).
* Le fabricant peut préassembler les quelques composants difficiles (assemblage partiel chez JLCPCB par exemple) : les participants soudent le reste.

## Tableau comparatif

| # | Projet | Thème | Microcontrôleur | Alimentation | Composants (env.) | Difficulté du routage | Effet « waouh » | Intérêt du boîtier |
|---|--------|-------|-----------------|--------------|-------------------|-----------------------|-----------------|--------------------|
| 1 | Clignotant LED | Lumière | Non (555) | CR2032 | 6 à 8 | Très facile | Faible | Faible |
| 2 | Chenillard LED | Lumière | Non (555 + CD4017) | CR2032 ou USB C | 15 à 20 | Moyen | Moyen | Moyen |
| 3 | Contrôleur de bande ARGB | Lumière | ATtiny85 | USB C 5 V | 10 à 12 | Facile | Très bon | Moyen |
| 4 | Lampe d'ambiance à anneau ARGB | Lumière | ATtiny85 | USB C 5 V | 15 à 25 | Moyen | Très bon | Très bon |
| 5 | Dé électronique | Jeu | ATtiny85 | CR2032 | 12 à 15 | Facile | Bon | Bon |
| 6 | Mini console de jeu | Jeu | ATtiny85 | USB C ou 2 × AAA | 12 à 15 | Facile | Excellent | Excellent |
| 7 | Simon / jeu de réflexe | Jeu | ATtiny84 | USB C ou 2 × AAA | 15 à 20 | Moyen | Bon | Très bon |
| 8 | Minuteur Pomodoro | Bureau | ATtiny85 | USB C 5 V | 12 à 18 | Moyen | Bon | Bon |
| 9 | Atari Punk Console | Son | Non (556) | Pile 9 V | 12 à 15 | Facile | Bon | Bon |
| 10 | Lampe ARGB extensible (4 LED + bande externe) | Lumière | ATtiny85 | USB C 5 V | 18 à 22 | Facile | Très bon | Très bon |

Les coûts indiqués plus bas sont des ordres de grandeur à vérifier au moment de la commande.

# Lumière

## 1. Clignotant LED (sans microcontrôleur)

* **Principe** : un timer 555 fait clignoter une ou deux LED. Peut prendre la forme d'un badge ou d'un porte clés.
* **Composants** : TLC555 ou ICM7555 (version CMOS, en DIP8 ou SOIC8), 2 résistances, 1 condensateur de temporisation, 1 ou 2 LED et leurs résistances, support de pile CR2032, interrupteur.
* **Points forts** : circuit entièrement explicable, aucun logiciel, très bon marché, routage trivial.
* **Points faibles** : comportement figé, objet peu utile après le workshop.
* **Attention** : le NE555 classique (bipolaire) ne fonctionne pas sur 3 V, il faut la version CMOS.

## 2. Chenillard LED (sans microcontrôleur)

* **Principe** : un 555 génère une horloge, un compteur CD4017 allume 10 LED l'une après l'autre.
* **Composants** : TLC555, CD4017 (DIP16 ou SOIC16), 10 LED, résistances, condensateurs, alimentation.
* **Points forts** : pas de logiciel, effet visuel plus riche, bon support pour expliquer la logique numérique.
* **Points faibles** : beaucoup de connexions à router pour un débutant, comportement toujours figé.

## 3. Contrôleur de bande LED ARGB (ATtiny85)

* **Principe** : petit boîtier alimenté en USB C qui pilote une bande ARGB 3 broches (WS2812B ou SK6812). Deux boutons : un pour changer d'effet (couleur fixe, arc en ciel, respiration, etc.), un pour la couleur, appui long pour la luminosité. Réglages conservés en EEPROM.
* **Composants** : ATtiny85, 2 boutons, connecteur USB C avec 2 résistances de 5,1 kΩ sur CC1 et CC2, condensateur de 470 à 1000 µF sur le 5 V de la bande, condensateur de 100 nF, résistance de 330 Ω en série sur la ligne de données, connecteur 3 broches pour la bande (JST XH ou bornier), connecteur ISP 2 × 3, fusible réarmable (optionnel).
* **Brochage proposé** : données sur PB0, boutons sur PB3 et PB4 (résistances de tirage internes), ce qui laisse les boutons hors des broches ISP.
* **Logiciel** : ATTinyCore et Adafruit NeoPixel. La RAM de 512 octets limite à environ 100 LED (3 octets par LED).
* **Alimentation** : une LED WS2812B peut tirer jusqu'à environ 60 mA en blanc. Plafonner la luminosité dans le code pour rester sous environ 500 mA, compatible avec tout port USB.
* **Points forts** : objet vraiment utile (bureau, chambre), très bon effet, carte simple et petite (environ 3 × 4 cm).
* **Points faibles** : la bande s'ajoute au coût du kit (environ 3 à 5 CHF pour 0,5 m à 60 LED/m) ; l'effet visuel est surtout hors du PCB.
* **Connecteur USB C** : à faire préassembler par le fabricant, ou version 6 broches « alimentation seule » (à tester), ou version 2 broches (sans CC, ne fonctionne qu'avec un câble USB A vers USB C).
* **Boîtier** : ouvertures pour l'USB C, les deux boutons et le câble de la bande ; possibilité de clip ou de fixation adhésive.

## 4. Lampe d'ambiance à anneau de LED ARGB (ATtiny85)

* **Principe** : même électronique que le projet 3, mais les LED WS2812B (boîtier 5050) sont **soudées directement sur le PCB**, disposées en cercle (8 à 12 LED). Le boîtier imprimé sert de socle et de diffuseur.
* **Composants** : ATtiny85, 8 à 12 WS2812B 5050 avec condensateurs de découplage, 2 boutons, USB C préassemblé, condensateur de réserve, résistance série sur les données.
* **Points forts** : tout l'effet est sur la carte et dans le boîtier, objet fini très présentable, bon exercice de soudure CMS « facile », boîtier le plus intéressant de la catégorie (diffuseur, socle).
* **Points faibles** : PCB plus grand (environ 5 à 6 cm de diamètre), donc impressions plus longues ; routage en cercle un peu plus délicat ; plus de composants à souder.
* **Variante** : diffuseur imprimé en PLA blanc ou naturel, socle dans la couleur commune.

## 10. Lampe ARGB extensible : 4 LED sur le PCB + bande externe (ATtiny85)

> **17.10.2026 : version simplifiée retenue pour le pilote (v2).** La version à 4 LED ci dessous (pilote v1) a été jugée trop complexe à router pour des débutants complets. Voir la section « Version simplifiée v2 » à la fin de cette fiche.

Combinaison des projets 3 et 4 : la lampe fonctionne seule, et un connecteur permet d'y brancher en option une bande ARGB externe (celle du kit ou celle du participant). **Prototype KiCad en cours de réalisation par Arthur pour la présentation au comité.**

### Principe

* **4 LED WS2812B 5050** sont soudées à la main sur le PCB, sous un diffuseur imprimé. Elles suffisent pour une lampe d'appoint ; pour plus de lumière, on branche une bande externe.
* Les WS2812B se pilotent en chaîne : le DOUT de la dernière LED de la carte est relié au connecteur de sortie. La bande externe devient la suite des LED de la carte.
* Deux boutons : effet, couleur, luminosité (appui long), et menu de réglage du nombre de LED de la bande (appui long sur les deux boutons). Réglages en EEPROM.

```
USB C 5 V → fusible → rail 5 V ──┬── ATtiny85
                                 ├── 4 LED WS2812B
                                 └── connecteur bande (5 V)

ATtiny85 PB0 → 330 Ω → LED 1 → LED 2 → LED 3 → LED 4 (DOUT) → 330 Ω → connecteur bande (DIN) → bande externe
```

### Nomenclature indicative

| Réf. | Composant | Boîtier suggéré | Remarque |
|------|-----------|-----------------|----------|
| U1 | ATtiny85 | DIP8 sur support (ATtiny85-20PU) ou SOIC8 | programmé à l'avance ; attention, l'ATtiny85-20SU a un boîtier SOIC large (208 mil), l'ATtiny85-20SSU un SOIC standard (150 mil) |
| D1 à D4 | WS2812B ou SK6812 | 5050 | soudées à la main ; éviter les versions 2020 ou 3535, trop petites |
| C1 à C4 | 100 nF | 1206 | un par LED |
| C5 | 100 nF | 1206 | découplage de l'ATtiny85 |
| C6 | 470 à 1000 µF, 10 V | électrolytique traversant | réserve sur le rail 5 V, près du connecteur bande |
| R1 | 330 Ω | 1206 | série sur la donnée vers LED 1 |
| R2 | 330 Ω | 1206 | série sur la donnée vers le connecteur bande |
| R3 | 10 kΩ | 1206 | tirage de RESET vers 5 V |
| R4, R5 | 5,1 kΩ | 1206 | CC1 et CC2 de l'USB C vers GND |
| F1 | fusible réarmable env. 1,5 A | 1812 | protection du rail 5 V |
| J1 | USB C (alimentation) | CMS | à faire préassembler |
| J2 | connecteur bande 3 broches (5 V, DIN, GND) | JST XH 2,50 mm traversant (B3B-XH-A) | prévu pour 3 A ; câble adaptateur vers la bande à prévoir |
| SW1, SW2 | boutons | 6 × 6 mm traversants ou CMS | |

### Brochage ATtiny85 proposé

| Broche | Fonction |
|--------|----------|
| PB0 (MOSI) | données LED, via R1 |
| PB1 (MISO) | libre (option : seconde sortie indépendante pour la bande) |
| PB2 (SCK) | libre |
| PB3 | bouton SW1 vers GND (tirage interne) |
| PB4 | bouton SW2 vers GND (tirage interne) |
| PB5 (RESET) | tirage 10 kΩ vers 5 V |

**PCB pilote sans connecteur ISP** : l'ATtiny85 est programmé hors de la carte (adaptateur ou breadboard) puis placé sur son support DIP. Un connecteur ISP 2 × 3 pourra être rajouté lors de la conception finale ; le brochage le permet déjà, puisque les boutons sont hors des broches ISP (PB0, PB1, PB2, RESET).

### Alimentation et courant

* Les 4 LED de la carte tirent au plus environ 240 mA. Avec une bande de 30 LED en plus, le total peut monter à environ 2 A en blanc à pleine puissance. Un chargeur USB C sans négociation ne garantit que 500 mA à 1,5 A selon le modèle.
* Le firmware **plafonne le courant total** (par exemple environ 1 A) en réduisant automatiquement la luminosité selon le nombre de LED et leur couleur.
* PCB : pistes 5 V et GND larges (au moins 1 mm) entre J1, F1 et J2 ; plan de masse ; C6 au plus près de J2.

### Logiciel

* ATTinyCore et Adafruit NeoPixel (ou light_ws2812, plus léger).
* RAM de 512 octets à 3 octets par LED : environ 100 LED au total, donc environ 90 LED de bande en plus des 4 de la carte (environ 1,5 m à 60 LED/m).
* Longueur de bande : maximum fixé dans le code (envoyer des données à des LED absentes est sans effet) ou réglable par menu et stockée en EEPROM.

### Conseils KiCad

* 4 LED se placent facilement à la main, en carré ou en croix autour du centre ; pas besoin d'outil de réseau. Pour un placement parfaitement symétrique, l'outil « Créer un réseau » (Create Array) en mode circulaire reste utilisable.
* Carte ronde ou carrée d'environ 35 à 45 mm : plus petite, donc impressions plus rapides.
* Les participants peuvent placer eux mêmes les 4 LED au jour 1 : c'est un bon exercice, sans être fastidieux.
* Bien marquer l'orientation des LED sur la sérigraphie (coin repéré de la broche 1) : une LED montée à l'envers coupe la chaîne pour toutes les suivantes et pour la bande.

### Évaluation

* **Points forts** : objet autonome et utile, extensible, effet visuel sur la carte et sur la bande, boîtier riche (diffuseur, socle, ouvertures), bon mélange de traversant et de CMS « facile », carte petite et routage court.
* **Points faibles** : avec 4 LED seulement, la lumière sous le diffuseur est moins homogène (prévoir assez de distance entre les LED et le diffuseur) et les animations « tournantes » sont plus saccadées ; gestion du courant à soigner.
* **Soudure des WS2812B** : sensibles à la chaleur, souder rapidement à température modérée (environ 300 à 350 °C) ; prévoir des LED de rechange dans le stock.
* **Boîtier** : diffuseur au dessus des LED, socle dans la couleur commune, ouvertures pour l'USB C, le connecteur de bande et les deux boutons.

### Version simplifiée v2 (pilote actuel)

Objectif : le minimum de composants et de connexions, pour qu'un débutant complet puisse refaire le schéma et le routage en une séance.

**Changements par rapport à la v1**
* 1 seule LED WS2812B sur la carte (au lieu de 4) ; la bande externe apporte le reste de la lumière.
* Alimentation par **prise jack 5,5 × 2,1 mm** et bloc secteur 5 V 2 A fourni dans le kit, au lieu de l'USB C : plus de résistances CC, plus de connecteur à pas fin à préassembler.
* Supprimés : fusible, tirage de RESET (l'ATtiny85 a un tirage interne sur RESET), résistance série vers la LED de la carte (piste très courte), condensateurs de découplage par LED.
* 1 seul bouton (appui court : effet suivant ; appui long : couleur ou luminosité). Un second bouton reste possible si le comité le souhaite.

**Nomenclature v2**

| Réf. | Composant | Boîtier / empreinte | Rôle |
|------|-----------|---------------------|------|
| U1 | ATtiny85‑20PU + support DIP8 | `Package_DIP:DIP-8_W7.62mm_LongPads` | microcontrôleur, programmé à l'avance |
| D1 | WS2812B | `LED_SMD:LED_WS2812B_PLCC4_5.0x5.0mm_P3.2mm` | LED de la carte |
| C1 | 100 nF | 1206 HandSolder | découplage, placé entre U1 et D1 |
| C2 | 220 à 470 µF, 10 V | `Capacitor_THT:CP_Radial_D6.3mm_P2.50mm` ou D8 | réserve pour la bande, près de l'entrée 5 V |
| R1 | 330 Ω | 1206 HandSolder | protection de la sortie vers la bande (recommandée, retirable) |
| SW1 | bouton 6 × 6 mm | `Button_Switch_THT:SW_PUSH_6mm` | commande |
| J1 | JST XH 3 broches coudé | `Connector_JST:JST_XH_S3B-XH-A_1x03_P2.50mm_Horizontal` | sortie vers la bande (5V, DIN, GND) |
| J2 | prise jack 5,5 × 2,1 mm | `Connector_BarrelJack:BarrelJack_Horizontal` | entrée 5 V (centre = +) |

8 composants (plus le support DIP), **5 réseaux** seulement :

| Réseau | Connexions |
|--------|------------|
| +5V | J2 centre, U1 VCC (8), D1 VDD, C1, C2 +, J1 broche 1 |
| GND | J2 manchon, U1 GND (4), D1 VSS, C1, C2 −, SW1, J1 broche 3 |
| LED_IN | U1 PB0 (5) → D1 DIN |
| LED_OUT | D1 DOUT → R1 → J1 broche 2 |
| BTN | U1 PB3 (2) → SW1 |

**Points d'attention**
* Prise jack : risque de brancher un bloc 9 ou 12 V ou à polarité inversée. Fournir le bloc 5 V avec le kit et marquer « 5 V, centre + » en sérigraphie.
* Firmware : plafonner le courant total (par exemple 1,5 A avec un bloc 2 A) selon la longueur de bande.
* Avec un plan de masse sur la face arrière, le routage tient presque entièrement sur la face avant.
* Variante tout traversant : remplacer la WS2812B 5050 par une LED adressable 5 mm traversante (PL9823 ou WS2812D, 4 pattes).
* Carte estimée : environ 30 × 30 mm.

# Jeux et bureau

## 5. Dé électronique (ATtiny85)

* **Principe** : appui sur un bouton, les LED « roulent » puis affichent une face de dé au hasard.
* **Composants** : ATtiny85 (DIP8 sur support ou SOIC8), 7 LED groupées en 4 groupes, 4 résistances, 1 bouton, condensateur de découplage, support CR2032, interrupteur, connecteur ISP 2 × 3 (optionnel).
* **Points forts** : petite carte (environ 4 × 4 cm), objet ludique et compréhensible, peu de connexions, mise en veille logicielle pour économiser la pile.
* **Points faibles** : LED bleues ou blanches peu lumineuses sur 3 V (préférer rouge, jaune ou vert).
* **Boîtier** : fenêtres ou diffuseur pour les LED, accès au bouton et à la pile.
* **Coût** : de l'ordre de 3 à 5 CHF par participant hors boîtier.

## 6. Mini console de jeu (ATtiny85)

* **Principe** : petite console de poche avec écran OLED, boutons de direction et d'action, buzzer. Plusieurs jeux préchargés (Tetris, casse briques, etc.). Inspirée de projets open source existants comme TinyJoypad.
* **Composants** : ATtiny85, module écran OLED 0,96" 128 × 64 en I2C (SSD1306, 4 broches), 3 à 5 boutons, buzzer piézo, quelques résistances (pont diviseur pour lire plusieurs boutons sur une entrée analogique), condensateurs, alimentation, interrupteur, connecteur ISP.
* **Logiciel** : jeux open source existants à reprendre et adapter. **Vérifier les licences** avant de les distribuer.
* **Alimentation** : l'écran consomme trop pour une CR2032 ; prévoir USB C 5 V ou un support 2 × AAA.
* **Points forts** : de loin l'objet le plus motivant pour les participants ; routage simple (l'écran est un module) ; boîtier très riche (coque de console, fenêtre d'écran, capuchons de boutons imprimés).
* **Points faibles** : dépend de jeux tiers à valider ; le module écran est monté sur barrette, sa hauteur est à gérer dans le boîtier.
* **Coût** : de l'ordre de 5 à 8 CHF par participant hors boîtier (le module OLED coûte environ 2 à 3 CHF).

## 7. Simon / jeu de réflexe (ATtiny84)

* **Principe** : jeu de mémoire classique : la console joue une séquence de couleurs et de sons de plus en plus longue que le joueur doit reproduire. Variante : duel de réflexe à deux joueurs. Meilleur score conservé en EEPROM.
* **Composants** : ATtiny84 (DIP14 ou SOIC14, 11 broches utilisables), 4 LED de couleurs différentes et leurs résistances, 4 boutons (idéalement 12 × 12 mm), buzzer, condensateur de découplage, alimentation, interrupteur, connecteur ISP.
* **Pourquoi un ATtiny84** : 4 LED, 4 boutons et un buzzer demandent 9 broches, l'ATtiny85 n'en a que 5.
* **Alimentation** : en 3 V, les LED bleues éclairent mal ; préférer USB C ou 2 × AAA, ou choisir des couleurs sans bleu.
* **Points forts** : jeu connu de tous, très rejouable, bon exercice de placement symétrique dans KiCad ; boîtier intéressant (gros boutons colorés, diffuseurs au dessus des LED).
* **Points faibles** : plus de composants et de connexions que le dé ; puce moins courante que l'ATtiny85.

## 8. Minuteur Pomodoro (ATtiny85)

* **Principe** : minuteur de bureau 25 / 5 minutes avec afficheur 4 chiffres, bouton de démarrage et de pause, sonnerie à la fin de chaque période. Durées réglables.
* **Composants** : ATtiny85, afficheur 7 segments 4 chiffres, contrôleur TM1637 (en SOP20 soudable, ou module tout fait), 1 ou 2 boutons, buzzer, condensateurs, USB C.
* **Choix pédagogique** : souder directement le TM1637 et l'afficheur sur la carte apporte plus au routage qu'un module tout fait, mais ajoute des connexions.
* **Points forts** : objet utile au quotidien pour des étudiants ; seulement 2 fils de communication entre l'ATtiny et l'afficheur.
* **Points faibles** : l'afficheur consomme trop pour une pile bouton, d'où l'USB C ; moins ludique que les jeux.
* **Boîtier** : fenêtre pour l'afficheur (éventuellement filtre teinté), boutons accessibles, pied ou socle incliné pour poser sur un bureau.

# Son

## 9. Atari Punk Console (sans microcontrôleur)

* **Principe** : petit synthétiseur bruitiste classique. Un premier 555 en oscillateur pilote un second 555 en monostable ; deux potentiomètres changent la hauteur et le timbre du son.
* **Composants** : NE556 (double 555) ou deux NE555, 2 potentiomètres (environ 500 kΩ), quelques résistances et condensateurs, petit haut parleur ou buzzer, clip de pile 9 V, interrupteur ; prise jack 3,5 mm en option.
* **Points forts** : aucun logiciel, tout le circuit s'explique ; très amusant à utiliser ; projet classique bien documenté ; boîtier intéressant (passage des potentiomètres, boutons de potentiomètres imprimés, grille de haut parleur).
* **Points faibles** : usage plutôt ludique et ponctuel ; pile 9 V à fournir ; son volontairement « sale ».
* **Attention** : en 9 V, le NE556 ou NE555 classique (bipolaire) convient, pas besoin de version CMOS.

# Questions transversales

* **Microcontrôleur** : ATtiny85 recommandé (connu, traversant ou SOIC, Arduino) ; ATtiny84 si plus de broches nécessaires. Alternative très bon marché : CH32V003 en SOP8, mais nécessite un programmateur WCH LinkE et un environnement moins courant.
* **Programmation des puces** : en DIP sur support, on programme avant la distribution et on peut échanger une puce. En SOIC, programmer avant la soudure avec une pince ou un adaptateur SOIC, ou après la soudure via le connecteur ISP.
* **Reprogrammation par les participants** : prévoir un connecteur ISP et un programmateur à prêter à la permanence du lundi ; documenter la procédure dans le repo.
* **Alimentation** : CR2032 pour les projets à faible consommation (1, 2, 5) ; USB C 5 V ou 2 × AAA pour les projets avec écran ou LED ARGB (3, 4, 6, 7, 8, 10) ; pile 9 V pour l'Atari Punk Console (9).

# Idées écartées

* Thérémine optique, station météo de bureau, capteur d'humidité pour plante, véhicule de Braitenberg : non retenus pour la présentation au comité.
* Bouton ou clavier USB : doublon avec le kit Macropad.
* Lampe ou batterie Li‑ion rechargeable : risque de sécurité pour des débutants.
* Capteur de CO2 : capteur trop cher (15 à 25 CHF).
