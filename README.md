# Workshop PCB et boîtier : Robopoly

Workshop de [Robopoly](https://github.com/robopoly), l'association de robotique et makerspace de l'EPFL, pour apprendre à **concevoir un circuit imprimé (PCB)**, le **souder**, lui **dessiner un boîtier** et l'**imprimer en 3D**. Chaque participant repart avec un objet électronique fonctionnel et personnalisé.

Le workshop s'adresse aux **débutants complets** : aucune connaissance préalable en électronique, en KiCad ou en CAO 3D n'est nécessaire.

> **État du projet** : en préparation. Le circuit définitif n'est pas encore choisi. Une carte pilote (v2) a été fabriquée et soudée, elle sert à valider le format et le firmware.

## Principe

1. Les participants **recréent dans KiCad** un PCB défini à l'avance : schéma, placement, routage, vérification (DRC).
2. Ils **soudent** une carte de référence, identique pour tous et commandée en avance chez un fabricant.
3. Ils **dessinent le boîtier dans Fusion** à partir du modèle 3D (STEP) de la carte de référence, puis le personnalisent (forme, gravure, texte en relief).
4. Les boîtiers sont **imprimés en 3D** pendant la nuit sur les 6 imprimantes du local.
5. Chacun **assemble** sa carte dans son boîtier et repart avec.

Le PCB est figé avant le workshop. La version KiCad faite par les participants est un exercice d'apprentissage : la carte soudée est toujours la carte de référence. Personne n'attend une fabrication pendant le workshop, et une erreur de routage n'empêche personne de repartir avec un objet qui fonctionne.

## Déroulé

Le workshop se déroule sur **3 jours consécutifs**. La présence aux 3 séances est obligatoire.

| Jour | Contenu | Durée |
|------|---------|-------|
| 1 | Introduction, explication du circuit, PCB dans KiCad (schéma, placement, routage, DRC), comparaison avec la carte de référence | env. 2h30 |
| 2 | Soudure et test de la carte, dessin du boîtier dans Fusion, export STL, lancement des impressions | env. 3h |
| 3 | Récupération des impressions, finitions, assemblage, test final | env. 1h30 |

### À installer avant le jour 1

* [KiCad](https://www.kicad.org/download/) (version 10, la version exacte sera précisée à l'inscription).
* [Fusion](https://www.autodesk.com/products/fusion-360/personal) avec une licence éducation ou personnelle (gratuite).

Une checklist d'installation détaillée sera fournie dans `docs/`.

## Le circuit

Le choix du circuit est en cours. Les 10 projets étudiés (clignotant 555, chenillard, contrôleur de bande ARGB, dé électronique, mini console de jeu, Simon, minuteur Pomodoro, Atari Punk Console, lampes ARGB, etc.) sont comparés dans [PROJETS.md](PROJETS.md).

Contraintes retenues pour que tout reste faisable par un débutant :
* Moins d'une quinzaine de composants, traversants ou gros CMS (passifs en 1206, SOIC, SOT23, LED 5050, boutons 6 × 6 mm).
* Alimentation simple (jack 5 V, USB C ou pile).
* Pas de firmware à écrire : le microcontrôleur éventuel est programmé à l'avance.
* Routage simple, refaisable en une séance.
* Carte petite, pour que tous les boîtiers s'impriment en une nuit.

### Carte pilote v2 : lampe ARGB extensible

Prototype actuel, dans [hardware/KiCad/Workshop_PCB_simple/](hardware/KiCad/Workshop_PCB_simple/). Un ATtiny85 pilote une LED adressable WS2812B soudée sur la carte, ainsi qu'une bande LED externe branchée sur un connecteur JST. Un bouton change l'effet lumineux.

| Repère | Composant |
|--------|-----------|
| U1 | ATtiny85-20PU (DIP 8, sur support) |
| D1 | LED WS2812B (5050) |
| SW1 | Bouton poussoir 6 × 6 mm |
| J1 | Connecteur JST XH 3 broches (bande LED externe) |
| J2 | Jack d'alimentation 5 V |
| C1 | Condensateur 100 nF (1206) |
| C2 | Condensateur électrolytique 470 µF, 10 V |
| R1 | Résistance 330 Ω (1206), en série sur la ligne de données |
| R2 | Résistance 10 kΩ (1206), pull up du bouton |

Les fichiers de fabrication (Gerbers, BOM, positions) sont dans [production/](hardware/KiCad/Workshop_PCB_simple/production/).

La version v1 (4 LED, USB C, 2 boutons), jugée trop complexe pour des débutants, est conservée dans [hardware/KiCad/Workshop_PCB/](hardware/KiCad/Workshop_PCB/).

### Code de test

[Test_code_arduino/Test_code_arduino.ino](Test_code_arduino/Test_code_arduino.ino) teste la carte pilote : séquence rouge, vert, bleu au démarrage, puis 5 modes changés avec le bouton (test des couleurs, arc en ciel, chenillard, respiration, éteint).

* Bibliothèque nécessaire : **Adafruit NeoPixel** (gestionnaire de bibliothèques de l'IDE Arduino).
* Le même code compile pour un **Arduino Nano** branché dans le support de U1 avec des fils Dupont, ou pour l'**ATtiny85** (avec [ATTinyCore](https://github.com/SpenceKonde/ATTinyCore)) : les broches sont choisies automatiquement.
* Pour l'ATtiny85 : choisir « 8 MHz internal » et lancer une fois « Burn Bootloader » avant de téléverser, sinon la puce tourne à 1 MHz, trop lentement pour les LED WS2812B.

Le câblage avec l'Arduino Nano et les précautions d'alimentation sont décrits en tête du fichier.

## Organisation du repo

```
Workshop_PCB/
  README.md            ce fichier
  PROJETS.md           les 10 projets envisagés pour le PCB
  CLAUDE.md            suivi interne du projet (décisions, journal, prochaines étapes)
  hardware/KiCad/      projets KiCad des cartes pilotes
  Test_code_arduino/   code de test de la carte pilote
```

Dossiers prévus pour la suite :
* `template_kicad/` : projet KiCad de départ distribué aux participants (librairies configurées, contour et trous de fixation déjà placés).
* `casing/` : fichiers Fusion, STEP de la carte de référence et STL du boîtier de référence.
* `docs/` : guide pas à pas, slides et checklist d'installation.
* `bom/` : liste de composants et suivi des commandes.

## Rejouer le workshop

Le but est que n'importe quel membre du comité puisse animer le workshop avec les seuls fichiers de ce repo. Les supports nécessaires (guide, slides, projets de départ) seront ajoutés au fur et à mesure. En attendant, l'état d'avancement et les décisions prises sont tenus à jour dans [CLAUDE.md](CLAUDE.md).

## Kits Robopoly liés

* [Macropad](https://github.com/robopoly/Macropad) : clavier 9 touches soudé lors d'un workshop, format le plus proche de celui ci.
* [Kit Botanique](https://github.com/robopoly/Kit-Botanique) : kit ESP32 d'arrosage, conçu dans KiCad.
* [kicad-logo](https://github.com/robopoly/kicad-logo) : logo Robopoly pour la sérigraphie.

## Contact

Comité de Robopoly : comite@robopoly.ch. Permanence au local le lundi soir.

## Licence

Ce projet est publié sous licence [CC BY NC SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/deed.fr), comme les autres kits Robopoly. Le texte complet est dans [LICENSE.txt](LICENSE.txt).
